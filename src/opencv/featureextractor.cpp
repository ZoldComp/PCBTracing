#include "opencv/featureextractor.h"
#include <algorithm>

namespace pcb {

FeatureExtractor::FeatureExtractor() {
}

ComponentParameters FeatureExtractor::extract(const cv::Mat& image, 
                                               const cv::Rect& roi) const {
    ComponentParameters params;
    
    // Validate ROI
    if (roi.empty() || roi.x < 0 || roi.y < 0 || 
        roi.x + roi.width > image.cols || roi.y + roi.height > image.rows) {
        return params;
    }
    
    // Extract component region
    cv::Mat componentImage = image(roi).clone();
    
    // Preprocess for contour detection
    cv::Mat processed = preprocessImage(componentImage);
    
    // Find contours
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(processed, contours, hierarchy, 
                    cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    if (contours.empty()) {
        return params;
    }
    
    // Get largest contour (assumed to be the component)
    auto largestIt = std::max_element(contours.begin(), contours.end(),
        [](const std::vector<cv::Point>& a, const std::vector<cv::Point>& b) {
            return cv::contourArea(a) < cv::contourArea(b);
        });
    
    const std::vector<cv::Point>& mainContour = *largestIt;
    
    // Extract all features
    extractColorFeatures(componentImage, params);
    extractShapeFeatures(processed, params);
    extractSizeFeatures(componentImage, mainContour, params);
    
    // Detect shape type
    params.shapeType = detectShapeType(mainContour);
    
    // Calculate Hu moments
    params.huMoments = calculateHuMoments(mainContour);
    
    return params;
}

void FeatureExtractor::extractColorFeatures(const cv::Mat& image, 
                                            ComponentParameters& params) const {
    if (image.empty()) {
        return;
    }
    
    // Convert to RGB if necessary
    cv::Mat rgbImage;
    if (image.channels() == 3) {
        cv::cvtColor(image, rgbImage, cv::COLOR_BGR2RGB);
    } else {
        cv::cvtColor(image, rgbImage, cv::COLOR_GRAY2RGB);
    }
    
    // Calculate mean color
    cv::Scalar meanColor = cv::mean(rgbImage);
    params.primaryColor = QColor(static_cast<int>(meanColor[2]),  // R
                                 static_cast<int>(meanColor[1]),  // G
                                 static_cast<int>(meanColor[0])); // B
    
    // Extract color histogram
    params.colorHistogram = extractColorHistogram(rgbImage);
}

void FeatureExtractor::extractShapeFeatures(const cv::Mat& image, 
                                            ComponentParameters& params) const {
    if (image.empty()) {
        return;
    }
    
    // Find contours again for shape analysis
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(image, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    if (contours.empty()) {
        return;
    }
    
    // Get largest contour
    auto largestIt = std::max_element(contours.begin(), contours.end(),
        [](const std::vector<cv::Point>& a, const std::vector<cv::Point>& b) {
            return cv::contourArea(a) < cv::contourArea(b);
        });
    
    const std::vector<cv::Point>& contour = *largestIt;
    
    // Calculate circularity: 4*pi*area/perimeter^2
    double area = cv::contourArea(contour);
    double perimeter = cv::arcLength(contour, true);
    
    if (perimeter > 0) {
        params.circularity = 4.0 * CV_PI * area / (perimeter * perimeter);
    }
    
    // Calculate solidity: area / convex_hull_area
    std::vector<cv::Point> hull;
    cv::convexHull(contour, hull);
    double hullArea = cv::contourArea(hull);
    
    if (hullArea > 0) {
        params.solidity = area / hullArea;
    }
    
    // Fit ellipse for orientation
    if (contour.size() >= 5) {
        cv::RotatedRect ellipse = cv::fitEllipse(contour);
        params.orientation = ellipse.angle;
    }
}

void FeatureExtractor::extractSizeFeatures(const cv::Mat& image,
                                           const std::vector<cv::Point>& contour,
                                           ComponentParameters& params) const {
    if (contour.empty()) {
        return;
    }
    
    // Bounding rectangle
    cv::Rect boundingRect = cv::boundingRect(contour);
    params.boundingBoxSize = QSizeF(static_cast<qreal>(boundingRect.width),
                                    static_cast<qreal>(boundingRect.height));
    
    // Area and perimeter
    params.area = cv::contourArea(contour);
    params.perimeter = cv::arcLength(contour, true);
    
    // Aspect ratio
    if (boundingRect.height > 0) {
        params.aspectRatio = static_cast<double>(boundingRect.width) / 
                            static_cast<double>(boundingRect.height);
    }
}

ComponentParameters::ShapeType FeatureExtractor::detectShapeType(
    const std::vector<cv::Point>& contour) const {
    if (contour.empty()) {
        return ComponentParameters::ShapeType::Unknown;
    }
    
    double area = cv::contourArea(contour);
    double perimeter = cv::arcLength(contour, true);
    
    if (perimeter == 0) {
        return ComponentParameters::ShapeType::Unknown;
    }
    
    double circularity = 4.0 * CV_PI * area / (perimeter * perimeter);
    
    // Approximate contour to polygon
    double epsilon = 0.04 * perimeter;
    std::vector<cv::Point> approx;
    cv::approxPolyDP(contour, approx, epsilon, true);
    
    int vertices = static_cast<int>(approx.size());
    
    // Classify based on circularity and vertices
    if (circularity > 0.85) {
        return ComponentParameters::ShapeType::Circle;
    } else if (circularity > 0.6 && vertices > 4) {
        return ComponentParameters::ShapeType::Ellipse;
    } else if (vertices == 4) {
        return ComponentParameters::ShapeType::Rectangle;
    } else if (vertices > 4) {
        return ComponentParameters::ShapeType::Polygon;
    }
    
    return ComponentParameters::ShapeType::Unknown;
}

std::vector<double> FeatureExtractor::calculateHuMoments(
    const std::vector<cv::Point>& contour) const {
    std::vector<double> moments(7, 0.0);
    
    if (contour.empty()) {
        return moments;
    }
    
    cv::Moments hu = cv::moments(contour);
    cv::HuMoments(hu, &moments[0]);
    
    // Apply log transform for better numerical stability
    for (int i = 0; i < 7; i++) {
        moments[i] = -std::copysign(1.0, moments[i]) * std::log10(std::abs(moments[i]));
    }
    
    return moments;
}

std::vector<double> FeatureExtractor::extractColorHistogram(
    const cv::Mat& image) const {
    std::vector<double> histogram(256, 0.0);
    
    if (image.empty()) {
        return histogram;
    }
    
    // Convert to HSV for better color representation
    cv::Mat hsvImage;
    if (image.channels() == 3) {
        cv::cvtColor(image, hsvImage, cv::COLOR_RGB2HSV);
    } else {
        return histogram;
    }
    
    // Calculate histogram for Hue channel
    int histSize = 256;
    float range[] = {0, 256};
    const float* ranges[] = {range};
    int channels[] = {0};
    
    cv::Mat hist;
    cv::calcHist(&hsvImage, 1, channels, cv::noArray(), hist, 1, &histSize, ranges);
    
    // Normalize
    double total = cv::sum(hist)[0];
    if (total > 0) {
        for (int i = 0; i < histSize; i++) {
            histogram[i] = hist.at<float>(i) / total;
        }
    }
    
    return histogram;
}

cv::Mat FeatureExtractor::preprocessImage(const cv::Mat& image) const {
    cv::Mat result;
    
    if (image.empty()) {
        return result;
    }
    
    // Convert to grayscale
    if (image.channels() == 3) {
        cv::cvtColor(image, result, cv::COLOR_BGR2GRAY);
    } else {
        result = image.clone();
    }
    
    // Apply Gaussian blur
    cv::GaussianBlur(result, result, cv::Size(5, 5), 1.5);
    
    // Apply adaptive thresholding
    cv::adaptiveThreshold(result, result, 255,
                         cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                         cv::THRESH_BINARY_INV, 11, 2);
    
    // Morphological operations to remove noise
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    cv::morphologyEx(result, result, cv::MORPH_CLOSE, kernel, cv::Point(-1, -1), 2);
    cv::morphologyEx(result, result, cv::MORPH_OPEN, kernel, cv::Point(-1, -1), 1);
    
    return result;
}

} // namespace pcb

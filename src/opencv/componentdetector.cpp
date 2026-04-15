#include "opencv/componentdetector.h"
#include "opencv/featureextractor.h"
#include <algorithm>

namespace pcb {

ComponentDetector::ComponentDetector() {
}

std::vector<Component> ComponentDetector::detectComponents(const cv::Mat& image) {
    std::vector<Component> components;
    
    if (image.empty()) {
        return components;
    }
    
    // Preprocess image
    cv::Mat processed = preprocessForDetection(image);
    
    // Find contours
    std::vector<std::vector<cv::Point>> contours = findComponentContours(processed);
    
    // Filter contours
    std::vector<std::vector<cv::Point>> filteredContours = filterContours(contours);
    
    // Create components from contours
    for (const auto& contour : filteredContours) {
        Component component = createComponentFromContour(contour, image);
        if (component.getBoundingRect().isValid()) {
            components.push_back(component);
        }
    }
    
    return components;
}

int ComponentDetector::markReferenceComponent(std::vector<Component>& components,
                                              const QPointF& point) {
    cv::Point2f clickPoint(static_cast<float>(point.x()), 
                          static_cast<float>(point.y()));
    
    for (size_t i = 0; i < components.size(); ++i) {
        cv::Rect2f rect(
            static_cast<float>(components[i].getBoundingRect().x()),
            static_cast<float>(components[i].getBoundingRect().y()),
            static_cast<float>(components[i].getBoundingRect().width()),
            static_cast<float>(components[i].getBoundingRect().height())
        );
        
        if (rect.contains(clickPoint)) {
            // Clear any existing reference
            clearMarkings(components);
            
            // Mark as reference
            components[i].setStatus(Component::Status::Reference);
            return static_cast<int>(i);
        }
    }
    
    return -1;
}

int ComponentDetector::markMatchingComponents(std::vector<Component>& components,
                                             int colorTolerance,
                                             double sizeTolerance,
                                             double shapeTolerance) {
    // Find reference component
    Component* reference = getReferenceComponent(components);
    
    if (!reference) {
        return 0;
    }
    
    int matchCount = 0;
    
    // Mark all matching components
    for (auto& component : components) {
        if (component.getStatus() == Component::Status::Reference) {
            continue; // Skip reference
        }
        
        if (component.matches(*reference, colorTolerance, sizeTolerance, shapeTolerance)) {
            component.setStatus(Component::Status::Matched);
            matchCount++;
        } else {
            component.setStatus(Component::Status::Unmarked);
        }
    }
    
    return matchCount;
}

void ComponentDetector::clearMarkings(std::vector<Component>& components) {
    for (auto& component : components) {
        if (component.getStatus() != Component::Status::Excluded) {
            component.setStatus(Component::Status::Unmarked);
        }
    }
}

Component* ComponentDetector::getReferenceComponent(std::vector<Component>& components) {
    for (auto& component : components) {
        if (component.getStatus() == Component::Status::Reference) {
            return &component;
        }
    }
    
    return nullptr;
}

int ComponentDetector::getMatchedCount(const std::vector<Component>& components) const {
    int count = 0;
    
    for (const auto& component : components) {
        if (component.getStatus() == Component::Status::Matched) {
            count++;
        }
    }
    
    return count;
}

int ComponentDetector::getReferenceCount(const std::vector<Component>& components) const {
    int count = 0;
    
    for (const auto& component : components) {
        if (component.getStatus() == Component::Status::Reference) {
            count++;
        }
    }
    
    return count;
}

cv::Mat ComponentDetector::drawMarkings(const cv::Mat& image,
                                        const std::vector<Component>& components) const {
    cv::Mat result = image.clone();
    
    // Convert to BGR if grayscale
    if (result.channels() == 1) {
        cv::cvtColor(result, result, cv::COLOR_GRAY2BGR);
    }
    
    for (const auto& component : components) {
        switch (component.getStatus()) {
            case Component::Status::Reference:
                drawComponentBox(result, component, cv::Scalar(0, 255, 0), 3); // Green
                drawComponentLabel(result, component, "REF", cv::Scalar(0, 255, 0));
                break;
                
            case Component::Status::Matched:
                drawComponentBox(result, component, cv::Scalar(255, 0, 0), 2); // Blue
                drawComponentLabel(result, component, "MATCH", cv::Scalar(255, 0, 0));
                break;
                
            case Component::Status::Excluded:
                drawComponentBox(result, component, cv::Scalar(0, 0, 255), 2); // Red
                drawComponentLabel(result, component, "EXCL", cv::Scalar(0, 0, 255));
                break;
                
            default:
                // Draw unmarked components with thin gray line
                drawComponentBox(result, component, cv::Scalar(128, 128, 128), 1);
                break;
        }
    }
    
    return result;
}

cv::Mat ComponentDetector::preprocessForDetection(const cv::Mat& image) const {
    cv::Mat result;
    
    if (image.empty()) {
        return result;
    }
    
    // Convert to grayscale
    cv::Mat gray;
    if (image.channels() == 3) {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = image.clone();
    }
    
    // Apply Gaussian blur
    cv::GaussianBlur(gray, result, cv::Size(5, 5), 1.5);
    
    // Apply adaptive thresholding
    cv::adaptiveThreshold(result, result, 255,
                         cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                         cv::THRESH_BINARY_INV, 11, 2);
    
    // Morphological operations
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    cv::morphologyEx(result, result, cv::MORPH_CLOSE, kernel, cv::Point(-1, -1), 2);
    cv::morphologyEx(result, result, cv::MORPH_OPEN, kernel, cv::Point(-1, -1), 1);
    
    return result;
}

std::vector<std::vector<cv::Point>> ComponentDetector::findComponentContours(
    const cv::Mat& image) const {
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    
    if (image.empty()) {
        return contours;
    }
    
    cv::findContours(image, contours, hierarchy, 
                    cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    return contours;
}

std::vector<std::vector<cv::Point>> ComponentDetector::filterContours(
    const std::vector<std::vector<cv::Point>>& contours,
    double minArea,
    double maxArea) const {
    std::vector<std::vector<cv::Point>> filtered;
    
    for (const auto& contour : contours) {
        double area = cv::contourArea(contour);
        
        if (area >= minArea && area <= maxArea) {
            filtered.push_back(contour);
        }
    }
    
    return filtered;
}

Component ComponentDetector::createComponentFromContour(
    const std::vector<cv::Point>& contour,
    const cv::Mat& image) const {
    // Get bounding rectangle
    cv::Rect boundingRect = cv::boundingRect(contour);
    
    // Create component
    Component component(QRectF(boundingRect.x, boundingRect.y,
                               boundingRect.width, boundingRect.height));
    
    // Extract features if we have a source image
    if (!image.empty()) {
        FeatureExtractor extractor;
        
        // Ensure ROI is within image bounds
        cv::Rect roi = boundingRect & cv::Rect(0, 0, image.cols, image.rows);
        
        if (!roi.empty()) {
            ComponentParameters params = extractor.extract(image, roi);
            component.setParameters(params);
        }
    }
    
    return component;
}

void ComponentDetector::drawComponentBox(cv::Mat& image,
                                        const Component& component,
                                        const cv::Scalar& color,
                                        int thickness) const {
    cv::Rect2f rect(
        static_cast<float>(component.getBoundingRect().x()),
        static_cast<float>(component.getBoundingRect().y()),
        static_cast<float>(component.getBoundingRect().width()),
        static_cast<float>(component.getBoundingRect().height())
    );
    
    cv::Point2f corners[4];
    rect.points(corners);
    
    for (int i = 0; i < 4; i++) {
        cv::line(image, corners[i], corners[(i + 1) % 4], color, thickness);
    }
}

void ComponentDetector::drawComponentLabel(cv::Mat& image,
                                          const Component& component,
                                          const QString& text,
                                          const cv::Scalar& color) const {
    cv::Point2f center(
        static_cast<float>(component.getBoundingRect().center().x()),
        static_cast<float>(component.getBoundingRect().center().y() - 10)
    );
    
    cv::putText(image, text.toStdString(), center,
               cv::FONT_HERSHEY_SIMPLEX, 0.5, color, 1);
}

} // namespace pcb

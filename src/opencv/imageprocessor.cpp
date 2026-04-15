#include "opencv/imageprocessor.h"

namespace pcb {

ImageProcessor::ImageProcessor() {
}

cv::Mat ImageProcessor::loadImage(const QString& filePath) const {
    std::string path = filePath.toStdString();
    cv::Mat image = cv::imread(path, cv::IMREAD_COLOR);
    
    if (image.empty()) {
        qWarning("Failed to load image: %s", filePath.toUtf8().constData());
    }
    
    return image;
}

bool ImageProcessor::saveImage(const cv::Mat& image, const QString& filePath) const {
    std::string path = filePath.toStdString();
    return cv::imwrite(path, image);
}

cv::Mat ImageProcessor::qImageToMat(const QImage& image) const {
    if (image.isNull()) {
        return cv::Mat();
    }
    
    cv::Mat mat;
    
    switch (image.format()) {
        case QImage::Format_RGB888: {
            // Convert RGB to BGR for OpenCV
            mat = cv::Mat(image.height(), image.width(), CV_8UC3, 
                         const_cast<uchar*>(image.bits()), 
                         static_cast<size_t>(image.bytesPerLine()));
            cv::cvtColor(mat, mat, cv::COLOR_RGB2BGR);
            break;
        }
        
        case QImage::Format_ARGB32:
        case QImage::Format_RGBA8888: {
            // Convert RGBA to BGRA for OpenCV
            mat = cv::Mat(image.height(), image.width(), CV_8UC4, 
                         const_cast<uchar*>(image.bits()), 
                         static_cast<size_t>(image.bytesPerLine()));
            cv::cvtColor(mat, mat, cv::COLOR_RGBA2BGRA);
            break;
        }
        
        case QImage::Format_Grayscale8: {
            mat = cv::Mat(image.height(), image.width(), CV_8UC1, 
                         const_cast<uchar*>(image.bits()), 
                         static_cast<size_t>(image.bytesPerLine()));
            break;
        }
        
        default: {
            // Convert to RGB888 first
            QImage converted = image.convertToFormat(QImage::Format_RGB888);
            mat = cv::Mat(converted.height(), converted.width(), CV_8UC3, 
                         const_cast<uchar*>(converted.bits()), 
                         static_cast<size_t>(converted.bytesPerLine()));
            cv::cvtColor(mat, mat, cv::COLOR_RGB2BGR);
            break;
        }
    }
    
    return mat.clone(); // Return a copy to avoid memory issues
}

QImage ImageProcessor::matToQImage(const cv::Mat& image) const {
    if (image.empty()) {
        return QImage();
    }
    
    switch (image.type()) {
        case CV_8UC1:
            return mat8uToQImage(image);
            
        case CV_8UC3:
            return matBGRToQImage(image);
            
        case CV_8UC4: {
            cv::Mat bgra;
            cv::cvtColor(image, bgra, cv::COLOR_BGRA2RGBA);
            return QImage(bgra.data, bgra.cols, bgra.rows, 
                         static_cast<int>(bgra.step), 
                         QImage::Format_RGBA8888);
        }
        
        default: {
            // Convert to 8-bit grayscale
            cv::Mat gray;
            if (image.channels() == 3) {
                cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
            } else {
                image.convertTo(gray, CV_8UC1);
            }
            return mat8uToQImage(gray);
        }
    }
}

cv::Mat ImageProcessor::toGrayscale(const cv::Mat& image) const {
    if (image.empty()) {
        return cv::Mat();
    }
    
    cv::Mat gray;
    if (image.channels() == 3) {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = image.clone();
    }
    
    return gray;
}

cv::Mat ImageProcessor::applyGaussianBlur(const cv::Mat& image, 
                                          int kernelSize) const {
    if (image.empty()) {
        return cv::Mat();
    }
    
    // Ensure kernel size is odd and positive
    if (kernelSize % 2 == 0 || kernelSize <= 0) {
        kernelSize = 5;
    }
    
    cv::Mat blurred;
    cv::GaussianBlur(image, blurred, cv::Size(kernelSize, kernelSize), 1.5);
    
    return blurred;
}

cv::Mat ImageProcessor::applyCannyEdge(const cv::Mat& image,
                                       double threshold1,
                                       double threshold2) const {
    if (image.empty()) {
        return cv::Mat();
    }
    
    cv::Mat edges;
    cv::Mat gray = toGrayscale(image);
    cv::Canny(gray, edges, threshold1, threshold2);
    
    return edges;
}

cv::Mat ImageProcessor::resizeMaintainAspectRatio(const cv::Mat& image,
                                                  int maxWidth,
                                                  int maxHeight) const {
    if (image.empty()) {
        return cv::Mat();
    }
    
    double widthRatio = static_cast<double>(maxWidth) / image.cols;
    double heightRatio = static_cast<double>(maxHeight) / image.rows;
    
    // Use the smaller ratio to ensure image fits within bounds
    double scale = std::min(widthRatio, heightRatio);
    
    // Don't upscale
    if (scale > 1.0) {
        scale = 1.0;
    }
    
    int newWidth = static_cast<int>(image.cols * scale);
    int newHeight = static_cast<int>(image.rows * scale);
    
    cv::Mat resized;
    cv::resize(image, resized, cv::Size(newWidth, newHeight), 0, 0, cv::INTER_AREA);
    
    return resized;
}

cv::Mat ImageProcessor::enhanceContrast(const cv::Mat& image) const {
    if (image.empty()) {
        return cv::Mat();
    }
    
    cv::Mat enhanced;
    
    if (image.channels() == 3) {
        // Convert to LAB color space
        cv::Mat lab;
        cv::cvtColor(image, lab, cv::COLOR_BGR2LAB);
        
        // Split channels
        std::vector<cv::Mat> channels(3);
        cv::split(lab, channels);
        
        // Apply CLAHE to L channel
        cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE(2.0, cv::Size(8, 8));
        clahe->apply(channels[0], channels[0]);
        
        // Merge channels back
        cv::merge(channels, lab);
        
        // Convert back to BGR
        cv::cvtColor(lab, enhanced, cv::COLOR_LAB2BGR);
    } else {
        // Apply CLAHE directly to grayscale
        cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE(2.0, cv::Size(8, 8));
        clahe->apply(image, enhanced);
    }
    
    return enhanced;
}

QImage ImageProcessor::mat8uToQImage(const cv::Mat& mat) const {
    return QImage(mat.data, mat.cols, mat.rows, 
                 static_cast<int>(mat.step), 
                 QImage::Format_Grayscale8);
}

QImage ImageProcessor::matBGRToQImage(const cv::Mat& mat) const {
    cv::Mat rgb;
    cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
    return QImage(rgb.data, rgb.cols, rgb.rows, 
                 static_cast<int>(rgb.step), 
                 QImage::Format_RGB888);
}

} // namespace pcb

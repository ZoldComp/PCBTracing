#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <opencv2/opencv.hpp>
#include <QString>
#include <QImage>

namespace pcb {

/**
 * @brief Handles image loading, conversion, and basic processing
 * Bridge between Qt image formats and OpenCV
 */
class ImageProcessor {
public:
    /**
     * @brief Default constructor
     */
    ImageProcessor();
    
    /**
     * @brief Load image from file
     * @param filePath Path to image file
     * @return OpenCV Mat image, empty if failed
     */
    cv::Mat loadImage(const QString& filePath) const;
    
    /**
     * @brief Save image to file
     * @param image Image to save
     * @param filePath Output file path
     * @return True if successful
     */
    bool saveImage(const cv::Mat& image, const QString& filePath) const;
    
    /**
     * @brief Convert QImage to cv::Mat
     * @param image Qt image
     * @return OpenCV Mat
     */
    cv::Mat qImageToMat(const QImage& image) const;
    
    /**
     * @brief Convert cv::Mat to QImage
     * @param image OpenCV Mat
     * @return Qt image
     */
    QImage matToQImage(const cv::Mat& image) const;
    
    /**
     * @brief Convert image to grayscale
     * @param image Input image
     * @return Grayscale image
     */
    cv::Mat toGrayscale(const cv::Mat& image) const;
    
    /**
     * @brief Apply Gaussian blur
     * @param image Input image
     * @param kernelSize Blur kernel size
     * @return Blurred image
     */
    cv::Mat applyGaussianBlur(const cv::Mat& image, 
                             int kernelSize = 5) const;
    
    /**
     * @brief Apply Canny edge detection
     * @param image Input image (grayscale)
     * @param threshold1 First threshold
     * @param threshold2 Second threshold
     * @return Edge image
     */
    cv::Mat applyCannyEdge(const cv::Mat& image,
                          double threshold1 = 50,
                          double threshold2 = 150) const;
    
    /**
     * @brief Resize image maintaining aspect ratio
     * @param image Input image
     * @param maxWidth Maximum width
     * @param maxHeight Maximum height
     * @return Resized image
     */
    cv::Mat resizeMaintainAspectRatio(const cv::Mat& image,
                                     int maxWidth,
                                     int maxHeight) const;
    
    /**
     * @brief Enhance image contrast using CLAHE
     * @param image Input image (grayscale or color)
     * @return Enhanced image
     */
    cv::Mat enhanceContrast(const cv::Mat& image) const;
    
private:
    /**
     * @brief Convert single channel Mat to QImage
     */
    QImage mat8uToQImage(const cv::Mat& mat) const;
    
    /**
     * @brief Convert three channel Mat to QImage
     */
    QImage matBGRToQImage(const cv::Mat& mat) const;
};

} // namespace pcb

#endif // IMAGEPROCESSOR_H

#ifndef FEATUREEXTRACTOR_H
#define FEATUREEXTRACTOR_H

#include <opencv2/opencv.hpp>
#include "models/componentparameters.h"

namespace pcb {

/**
 * @brief Extracts visual features from component images
 * Responsible for analyzing color, shape, size, and other visual properties
 */
class FeatureExtractor {
public:
    /**
     * @brief Default constructor
     */
    FeatureExtractor();
    
    /**
     * @brief Extract parameters from a component region
     * @param image Source image (full PCB image)
     * @param roi Region of interest containing the component
     * @return Extracted component parameters
     */
    ComponentParameters extract(const cv::Mat& image, const cv::Rect& roi) const;
    
    /**
     * @brief Extract color features
     * @param image Component image (cropped to ROI)
     * @param params Parameters structure to fill
     */
    void extractColorFeatures(const cv::Mat& image, ComponentParameters& params) const;
    
    /**
     * @brief Extract shape features
     * @param image Component image (grayscale)
     * @param params Parameters structure to fill
     */
    void extractShapeFeatures(const cv::Mat& image, ComponentParameters& params) const;
    
    /**
     * @brief Extract size features
     * @param image Component image
     * @param contour Contour of the component
     * @param params Parameters structure to fill
     */
    void extractSizeFeatures(const cv::Mat& image, 
                            const std::vector<cv::Point>& contour,
                            ComponentParameters& params) const;
    
    /**
     * @brief Detect shape type from contour
     * @param contour Component contour
     * @return Detected shape type
     */
    ComponentParameters::ShapeType detectShapeType(
        const std::vector<cv::Point>& contour) const;
    
    /**
     * @brief Calculate Hu moments for shape matching
     * @param contour Component contour
     * @return Vector of 7 Hu moments
     */
    std::vector<double> calculateHuMoments(
        const std::vector<cv::Point>& contour) const;
    
    /**
     * @brief Extract color histogram
     * @param image Component image
     * @return Normalized color histogram
     */
    std::vector<double> extractColorHistogram(const cv::Mat& image) const;
    
private:
    /**
     * @brief Preprocess image for feature extraction
     * @param image Input image
     * @return Preprocessed image
     */
    cv::Mat preprocessImage(const cv::Mat& image) const;
};

} // namespace pcb

#endif // FEATUREEXTRACTOR_H

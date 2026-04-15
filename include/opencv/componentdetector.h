#ifndef COMPONENTDETECTOR_H
#define COMPONENTDETECTOR_H

#include <opencv2/opencv.hpp>
#include <vector>
#include "models/component.h"

namespace pcb {

/**
 * @brief Detects and manages PCB components
 * Handles component detection, matching, and marking
 */
class ComponentDetector {
public:
    /**
     * @brief Default constructor
     */
    ComponentDetector();
    
    /**
     * @brief Detect all components in an image
     * @param image PCB image
     * @return List of detected components
     */
    std::vector<Component> detectComponents(const cv::Mat& image);
    
    /**
     * @brief Mark a component as reference
     * @param components List of all components
     * @param point Point clicked by user
     * @return Index of marked component, -1 if none found
     */
    int markReferenceComponent(std::vector<Component>& components,
                               const QPointF& point);
    
    /**
     * @brief Automatically mark all matching components
     * @param components List of all components
     * @param colorTolerance Color tolerance for matching
     * @param sizeTolerance Size tolerance for matching
     * @param shapeTolerance Shape tolerance for matching
     * @return Number of components matched
     */
    int markMatchingComponents(std::vector<Component>& components,
                              int colorTolerance = 30,
                              double sizeTolerance = 0.2,
                              double shapeTolerance = 0.15);
    
    /**
     * @brief Clear all markings
     * @param components List of components to clear
     */
    void clearMarkings(std::vector<Component>& components);
    
    /**
     * @brief Get reference component
     * @param components List of components
     * @return Pointer to reference component, nullptr if none
     */
    Component* getReferenceComponent(std::vector<Component>& components);
    
    /**
     * @brief Get count of matched components
     * @param components List of components
     * @return Number of matched components
     */
    int getMatchedCount(const std::vector<Component>& components) const;
    
    /**
     * @brief Get count of reference components
     * @param components List of components
     * @return Number of reference components (should be 0 or 1)
     */
    int getReferenceCount(const std::vector<Component>& components) const;
    
    /**
     * @brief Export marked components to image
     * @param image Base image
     * @param components List of components with markings
     * @return Image with markings drawn
     */
    cv::Mat drawMarkings(const cv::Mat& image, 
                        const std::vector<Component>& components) const;
    
private:
    /**
     * @brief Preprocess image for component detection
     * @param image Input image
     * @return Preprocessed image
     */
    cv::Mat preprocessForDetection(const cv::Mat& image) const;
    
    /**
     * @brief Find contours that represent components
     * @param image Preprocessed image
     * @return List of component contours
     */
    std::vector<std::vector<cv::Point>> findComponentContours(
        const cv::Mat& image) const;
    
    /**
     * @brief Filter contours to remove noise and non-components
     * @param contours Input contours
     * @param minArea Minimum area threshold
     * @param maxArea Maximum area threshold
     * @return Filtered contours
     */
    std::vector<std::vector<cv::Point>> filterContours(
        const std::vector<std::vector<cv::Point>>& contours,
        double minArea = 100.0,
        double maxArea = 50000.0) const;
    
    /**
     * @brief Create component from contour
     * @param contour Component contour
     * @param image Source image for feature extraction
     * @return Component object
     */
    Component createComponentFromContour(
        const std::vector<cv::Point>& contour,
        const cv::Mat& image) const;
    
    /**
     * @brief Draw component bounding box
     * @param image Image to draw on
     * @param component Component to draw
     * @param color Drawing color
     * @param thickness Line thickness
     */
    void drawComponentBox(cv::Mat& image,
                         const Component& component,
                         const cv::Scalar& color,
                         int thickness = 2) const;
    
    /**
     * @brief Draw component label
     * @param image Image to draw on
     * @param component Component to label
     * @param text Label text
     * @param color Text color
     */
    void drawComponentLabel(cv::Mat& image,
                           const Component& component,
                           const QString& text,
                           const cv::Scalar& color) const;
};

} // namespace pcb

#endif // COMPONENTDETECTOR_H

#ifndef COMPONENTPARAMETERS_H
#define COMPONENTPARAMETERS_H

#include <QString>
#include <QColor>
#include <QSizeF>
#include <vector>

namespace pcb {

/**
 * @brief Structure to hold component visual parameters
 * Used for matching components based on visual characteristics
 */
struct ComponentParameters {
    // Color properties
    QColor primaryColor;
    QColor secondaryColor;
    std::vector<double> colorHistogram; // Normalized color histogram
    
    // Shape properties
    enum class ShapeType {
        Rectangle,
        Circle,
        Ellipse,
        Polygon,
        Unknown
    };
    
    ShapeType shapeType;
    double aspectRatio;       // width / height
    double circularity;       // 4*pi*area/perimeter^2
    double solidity;          // area / convex_hull_area
    std::vector<double> huMoments; // Hu moments for shape matching
    
    // Size properties
    QSizeF boundingBoxSize;   // Width and height in pixels
    double area;              // Area in pixels squared
    double perimeter;         // Perimeter in pixels
    
    // Orientation
    double orientation;       // Angle in degrees
    
    // Constructor
    ComponentParameters();
    
    /**
     * @brief Calculate similarity score with another component
     * @param other The other component parameters to compare
     * @return Similarity score (0.0 - 1.0, where 1.0 is identical)
     */
    double calculateSimilarity(const ComponentParameters& other) const;
    
    /**
     * @brief Check if parameters match within tolerance
     * @param other The other component parameters
     * @param colorTolerance Color tolerance (0-255)
     * @param sizeTolerance Size tolerance percentage (0.0-1.0)
     * @param shapeTolerance Shape tolerance (0.0-1.0)
     * @return True if parameters match within tolerances
     */
    bool matches(const ComponentParameters& other,
                 int colorTolerance = 30,
                 double sizeTolerance = 0.2,
                 double shapeTolerance = 0.15) const;
    
    /**
     * @brief Convert to string representation
     * @return QString describing the parameters
     */
    QString toString() const;
};

} // namespace pcb

#endif // COMPONENTPARAMETERS_H

#include "models/componentparameters.h"
#include <cmath>
#include <algorithm>

namespace pcb {

ComponentParameters::ComponentParameters()
    : primaryColor(0, 0, 0)
    , secondaryColor(0, 0, 0)
    , colorHistogram(256, 0.0)
    , shapeType(ShapeType::Unknown)
    , aspectRatio(1.0)
    , circularity(1.0)
    , solidity(1.0)
    , huMoments(7, 0.0)
    , boundingBoxSize(0, 0)
    , area(0.0)
    , perimeter(0.0)
    , orientation(0.0)
{
}

double ComponentParameters::calculateSimilarity(const ComponentParameters& other) const {
    double colorWeight = 0.4;
    double shapeWeight = 0.35;
    double sizeWeight = 0.25;
    
    // Color similarity (using Euclidean distance in RGB space)
    int rDiff = primaryColor.red() - other.primaryColor.red();
    int gDiff = primaryColor.green() - other.primaryColor.green();
    int bDiff = primaryColor.blue() - other.primaryColor.blue();
    double colorDistance = std::sqrt(rDiff * rDiff + gDiff * gDiff + bDiff * bDiff);
    double maxColorDistance = std::sqrt(3 * 255 * 255);
    double colorSimilarity = 1.0 - (colorDistance / maxColorDistance);
    
    // Shape similarity
    double shapeSimilarity = 1.0;
    
    // Shape type match
    if (shapeType != other.shapeType) {
        shapeSimilarity -= 0.3;
    }
    
    // Aspect ratio difference
    double arDiff = std::abs(aspectRatio - other.aspectRatio);
    shapeSimilarity -= std::min(arDiff * 0.5, 0.3);
    
    // Circularity difference
    double circDiff = std::abs(circularity - other.circularity);
    shapeSimilarity -= std::min(circDiff * 0.5, 0.2);
    
    // Solidity difference
    double solidDiff = std::abs(solidity - other.solidity);
    shapeSimilarity -= std::min(solidDiff * 0.5, 0.2);
    
    shapeSimilarity = std::max(0.0, shapeSimilarity);
    
    // Size similarity
    double widthRatio = boundingBoxSize.width() / other.boundingBoxSize.width();
    double heightRatio = boundingBoxSize.height() / other.boundingBoxSize.height();
    
    // Handle division by zero
    if (other.boundingBoxSize.width() == 0 || other.boundingBoxSize.height() == 0) {
        widthRatio = 1.0;
        heightRatio = 1.0;
    }
    
    double sizeDiff = std::abs(std::log(widthRatio)) + std::abs(std::log(heightRatio));
    double sizeSimilarity = std::exp(-sizeDiff);
    
    // Weighted combination
    double totalSimilarity = colorWeight * colorSimilarity +
                            shapeWeight * shapeSimilarity +
                            sizeWeight * sizeSimilarity;
    
    return std::clamp(totalSimilarity, 0.0, 1.0);
}

bool ComponentParameters::matches(const ComponentParameters& other,
                                  int colorTolerance,
                                  double sizeTolerance,
                                  double shapeTolerance) const {
    // Check color match
    int rDiff = std::abs(primaryColor.red() - other.primaryColor.red());
    int gDiff = std::abs(primaryColor.green() - other.primaryColor.green());
    int bDiff = std::abs(primaryColor.blue() - other.primaryColor.blue());
    
    bool colorMatch = (rDiff <= colorTolerance && 
                       gDiff <= colorTolerance && 
                       bDiff <= colorTolerance);
    
    if (!colorMatch) {
        return false;
    }
    
    // Check shape type match
    if (shapeType != other.shapeType) {
        return false;
    }
    
    // Check aspect ratio
    double arDiff = std::abs(aspectRatio - other.aspectRatio);
    if (arDiff > shapeTolerance) {
        return false;
    }
    
    // Check circularity
    double circDiff = std::abs(circularity - other.circularity);
    if (circDiff > shapeTolerance) {
        return false;
    }
    
    // Check size
    double widthDiff = std::abs(boundingBoxSize.width() - other.boundingBoxSize.width());
    double heightDiff = std::abs(boundingBoxSize.height() - other.boundingBoxSize.height());
    
    double maxWidth = std::max(boundingBoxSize.width(), other.boundingBoxSize.width());
    double maxHeight = std::max(boundingBoxSize.height(), other.boundingBoxSize.height());
    
    if (maxWidth > 0 && widthDiff / maxWidth > sizeTolerance) {
        return false;
    }
    
    if (maxHeight > 0 && heightDiff / maxHeight > sizeTolerance) {
        return false;
    }
    
    return true;
}

QString ComponentParameters::toString() const {
    QString result;
    result += QString("Shape: ");
    
    switch (shapeType) {
        case ShapeType::Rectangle: result += "Rectangle"; break;
        case ShapeType::Circle: result += "Circle"; break;
        case ShapeType::Ellipse: result += "Ellipse"; break;
        case ShapeType::Polygon: result += "Polygon"; break;
        default: result += "Unknown"; break;
    }
    
    result += QString("\nSize: %1 x %2 px")
                  .arg(boundingBoxSize.width(), 0, 'f', 1)
                  .arg(boundingBoxSize.height(), 0, 'f', 1);
    result += QString("\nArea: %1 px²").arg(area, 0, 'f', 1);
    result += QString("\nAspect Ratio: %1").arg(aspectRatio, 0, 'f', 2);
    result += QString("\nCircularity: %1").arg(circularity, 0, 'f', 3);
    result += QString("\nOrientation: %1°").arg(orientation, 0, 'f', 1);
    result += QString("\nColor: RGB(%1, %2, %3)")
                  .arg(primaryColor.red())
                  .arg(primaryColor.green())
                  .arg(primaryColor.blue());
    
    return result;
}

} // namespace pcb

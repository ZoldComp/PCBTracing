#ifndef COMPONENT_H
#define COMPONENT_H

#include "models/componentparameters.h"
#include <QRectF>
#include <QPointF>
#include <QUuid>

namespace pcb {

/**
 * @brief Represents a detected component on the PCB
 */
class Component {
public:
    /**
     * @brief Component status enum
     */
    enum class Status {
        Unmarked,       // Not yet marked by user
        Reference,      // Marked as reference by user
        Matched,        // Automatically matched to reference
        Excluded        // Manually excluded from matching
    };
    
    /**
     * @brief Default constructor
     */
    Component();
    
    /**
     * @brief Constructor with position and size
     * @param boundingRect Bounding rectangle of the component
     */
    explicit Component(const QRectF& boundingRect);
    
    /**
     * @brief Get unique identifier
     * @return UUID string
     */
    QString getId() const { return m_id; }
    
    /**
     * @brief Get bounding rectangle
     * @return Bounding rectangle in image coordinates
     */
    QRectF getBoundingRect() const { return m_boundingRect; }
    
    /**
     * @brief Set bounding rectangle
     * @param rect New bounding rectangle
     */
    void setBoundingRect(const QRectF& rect) { m_boundingRect = rect; }
    
    /**
     * @brief Get center point
     * @return Center point of the component
     */
    QPointF getCenter() const;
    
    /**
     * @brief Get component parameters
     * @return Component parameters
     */
    ComponentParameters getParameters() const { return m_parameters; }
    
    /**
     * @brief Set component parameters
     * @param params Component parameters
     */
    void setParameters(const ComponentParameters& params) { m_parameters = params; }
    
    /**
     * @brief Get component status
     * @return Current status
     */
    Status getStatus() const { return m_status; }
    
    /**
     * @brief Set component status
     * @param status New status
     */
    void setStatus(Status status) { m_status = status; }
    
    /**
     * @brief Check if this component matches another
     * @param other Component to compare with
     * @param colorTolerance Color tolerance
     * @param sizeTolerance Size tolerance
     * @param shapeTolerance Shape tolerance
     * @return True if components match
     */
    bool matches(const Component& other,
                 int colorTolerance = 30,
                 double sizeTolerance = 0.2,
                 double shapeTolerance = 0.15) const;
    
    /**
     * @brief Calculate similarity score with another component
     * @param other Component to compare with
     * @return Similarity score (0.0 - 1.0)
     */
    double similarityTo(const Component& other) const;
    
    /**
     * @brief Check if component contains a point
     * @param point Point to check
     * @return True if point is inside component
     */
    bool contains(const QPointF& point) const;
    
private:
    QString m_id;                        ///< Unique identifier
    QRectF m_boundingRect;               ///< Bounding rectangle
    ComponentParameters m_parameters;    ///< Visual parameters
    Status m_status;                     ///< Current status
};

} // namespace pcb

#endif // COMPONENT_H

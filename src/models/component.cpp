#include "models/component.h"

namespace pcb {

Component::Component()
    : m_id(QUuid::createUuid().toString(QUuid::WithoutBraces))
    , m_boundingRect()
    , m_parameters()
    , m_status(Status::Unmarked)
{
}

Component::Component(const QRectF& boundingRect)
    : m_id(QUuid::createUuid().toString(QUuid::WithoutBraces))
    , m_boundingRect(boundingRect)
    , m_parameters()
    , m_status(Status::Unmarked)
{
}

QPointF Component::getCenter() const {
    return m_boundingRect.center();
}

bool Component::matches(const Component& other,
                        int colorTolerance,
                        double sizeTolerance,
                        double shapeTolerance) const {
    return m_parameters.matches(other.m_parameters, 
                                colorTolerance, 
                                sizeTolerance, 
                                shapeTolerance);
}

double Component::similarityTo(const Component& other) const {
    return m_parameters.calculateSimilarity(other.m_parameters);
}

bool Component::contains(const QPointF& point) const {
    return m_boundingRect.contains(point);
}

} // namespace pcb

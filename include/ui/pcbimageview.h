#ifndef PCBIMAGEVIEW_H
#define PCBIMAGEVIEW_H

#include <QWidget>
#include <QImage>
#include <QPointF>
#include <vector>
#include "models/component.h"

/**
 * @brief Custom widget for displaying PCB images with component markings
 * Handles mouse interaction for component selection
 */
class PCBImageView : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructor
     * @param parent Parent widget
     */
    explicit PCBImageView(QWidget *parent = nullptr);
    
    /**
     * @brief Set the displayed image
     * @param image Image to display
     */
    void setImage(const cv::Mat& image);
    
    /**
     * @brief Get current image
     * @return Current displayed image
     */
    cv::Mat getImage() const { return m_image; }
    
    /**
     * @brief Set detected components
     * @param components List of components
     */
    void setComponents(const std::vector<Component>& components);
    
    /**
     * @brief Get components
     * @return List of components
     */
    std::vector<Component> getComponents() const { return m_components; }

signals:
    /**
     * @brief Emitted when user clicks on a component
     * @param point Clicked point in image coordinates
     */
    void componentSelected(const QPointF& point);

protected:
    /**
     * @brief Handle paint events
     * @param event Paint event
     */
    void paintEvent(QPaintEvent *event) override;
    
    /**
     * @brief Handle mouse press events
     * @param event Mouse event
     */
    void mousePressEvent(QMouseEvent *event) override;
    
    /**
     * @brief Handle mouse move events for cursor feedback
     * @param event Mouse event
     */
    void mouseMoveEvent(QMouseEvent *event) override;
    
    /**
     * @brief Handle resize events
     * @param event Resize event
     */
    void resizeEvent(QResizeEvent *event) override;

private:
    /**
     * @brief Convert screen coordinates to image coordinates
     * @param screenPoint Point in screen coordinates
     * @return Point in image coordinates
     */
    QPointF screenToImage(const QPoint& screenPoint) const;
    
    /**
     * @brief Convert image coordinates to screen coordinates
     * @param imagePoint Point in image coordinates
     * @return Point in screen coordinates
     */
    QPoint imageToScreen(const QPointF& imagePoint) const;
    
    /**
     * @brief Draw image scaled to fit widget
     * @param painter Painter to use
     */
    void drawImage(QPainter& painter);
    
    /**
     * @brief Draw component markings
     * @param painter Painter to use
     */
    void drawComponents(QPainter& painter);

private:
    cv::Mat m_image;                          ///< Current image
    std::vector<Component> m_components;      ///< Detected components
    
    double m_scaleFactor;                     ///< Current scale factor
    QPoint m_offset;                          ///< Image offset in widget
    
    bool m_isDragging;                        ///< Drag state
    QPoint m_lastMousePos;                    ///< Last mouse position
};

#endif // PCBIMAGEVIEW_H

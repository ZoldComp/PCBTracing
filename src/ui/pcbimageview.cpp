#include "ui/pcbimageview.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include "opencv/imageprocessor.h"

PCBImageView::PCBImageView(QWidget *parent)
    : QWidget(parent)
    , m_scaleFactor(1.0)
    , m_offset(0, 0)
    , m_isDragging(false)
{
    setMinimumSize(400, 300);
    setMouseTracking(true);
    
    // Set background color
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
}

void PCBImageView::setImage(const cv::Mat& image) {
    m_image = image.clone();
    m_components.clear();
    
    // Calculate scale to fit
    if (!m_image.empty()) {
        updateScaleFactor();
    }
    
    update();
}

void PCBImageView::setComponents(const std::vector<Component>& components) {
    m_components = components;
    update();
}

void PCBImageView::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Fill background
    painter.fillRect(rect(), Qt::lightGray);
    
    if (m_image.empty()) {
        // Draw placeholder text
        painter.setPen(Qt::darkGray);
        QFont font = painter.font();
        font.setPointSize(14);
        painter.setFont(font);
        painter.drawText(rect(), Qt::AlignCenter, 
                        "No image loaded\nClick File > Open Image to load a PCB image");
        return;
    }
    
    drawImage(painter);
    drawComponents(painter);
}

void PCBImageView::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        if (event->modifiers() & Qt::ControlModifier) {
            // Ctrl+click for dragging
            m_isDragging = true;
            m_lastMousePos = event->pos();
            setCursor(Qt::ClosedHandCursor);
        } else {
            // Regular click for component selection
            QPointF imagePoint = screenToImage(event->pos());
            emit componentSelected(imagePoint);
        }
    } else if (event->button() == Qt::MiddleButton) {
        m_isDragging = true;
        m_lastMousePos = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
}

void PCBImageView::mouseMoveEvent(QMouseEvent *event) {
    if (m_isDragging) {
        QPoint delta = event->pos() - m_lastMousePos;
        m_offset += delta;
        m_lastMousePos = event->pos();
        update();
    }
    
    // Update cursor based on position
    if (!m_isDragging) {
        QPointF imagePoint = screenToImage(event->pos());
        
        bool overComponent = false;
        for (const auto& component : m_components) {
            if (component.contains(imagePoint)) {
                overComponent = true;
                break;
            }
        }
        
        setCursor(overComponent ? Qt::PointingHandCursor : Qt::ArrowCursor);
    }
}

void PCBImageView::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    
    if (!m_image.empty()) {
        updateScaleFactor();
        update();
    }
}

void PCBImageView::drawImage(QPainter& painter) {
    if (m_image.empty()) {
        return;
    }
    
    // Convert OpenCV Mat to QImage
    ImageProcessor processor;
    QImage qImage = processor.matToQImage(m_image);
    
    if (qImage.isNull()) {
        return;
    }
    
    // Calculate scaled size
    int scaledWidth = static_cast<int>(m_image.cols * m_scaleFactor);
    int scaledHeight = static_cast<int>(m_image.rows * m_scaleFactor);
    
    // Center the image
    m_offset.setX((width() - scaledWidth) / 2);
    m_offset.setY((height() - scaledHeight) / 2);
    
    // Draw image
    QRect targetRect(m_offset.x(), m_offset.y(), scaledWidth, scaledHeight);
    painter.drawImage(targetRect, qImage);
    
    // Draw border
    painter.setPen(QPen(Qt::black, 1));
    painter.drawRect(targetRect);
}

void PCBImageView::drawComponents(QPainter& painter) {
    for (const auto& component : m_components) {
        QRectF rect = component.getBoundingRect();
        
        // Scale rectangle
        QRectF scaledRect(
            rect.x() * m_scaleFactor + m_offset.x(),
            rect.y() * m_scaleFactor + m_offset.y(),
            rect.width() * m_scaleFactor,
            rect.height() * m_scaleFactor
        );
        
        // Choose color based on status
        QColor penColor;
        QColor brushColor;
        int penWidth = 2;
        
        switch (component.getStatus()) {
            case Component::Status::Reference:
                penColor = Qt::green;
                brushColor = QColor(0, 255, 0, 50);
                penWidth = 3;
                break;
                
            case Component::Status::Matched:
                penColor = Qt::blue;
                brushColor = QColor(0, 0, 255, 50);
                break;
                
            case Component::Status::Excluded:
                penColor = Qt::red;
                brushColor = QColor(255, 0, 0, 50);
                break;
                
            default:
                penColor = Qt::gray;
                brushColor = QColor(128, 128, 128, 30);
                penWidth = 1;
                break;
        }
        
        // Draw filled rectangle
        painter.setBrush(brushColor);
        painter.setPen(QPen(penColor, penWidth));
        painter.drawRect(scaledRect);
        
        // Draw label
        if (component.getStatus() != Component::Status::Unmarked) {
            QString label;
            switch (component.getStatus()) {
                case Component::Status::Reference: label = "REF"; break;
                case Component::Status::Matched: label = "MATCH"; break;
                case Component::Status::Excluded: label = "EXCL"; break;
                default: break;
            }
            
            if (!label.isEmpty()) {
                QFont font = painter.font();
                font.setPointSize(9);
                font.setBold(true);
                painter.setFont(font);
                painter.setPen(penColor);
                
                QRectF labelRect = scaledRect;
                labelRect.adjust(2, 2, -2, -2);
                painter.drawText(labelRect, Qt::AlignTop | Qt::AlignHCenter, label);
            }
        }
    }
}

QPointF PCBImageView::screenToImage(const QPoint& screenPoint) const {
    return QPointF(
        (screenPoint.x() - m_offset.x()) / m_scaleFactor,
        (screenPoint.y() - m_offset.y()) / m_scaleFactor
    );
}

QPoint PCBImageView::imageToScreen(const QPointF& imagePoint) const {
    return QPoint(
        static_cast<int>(imagePoint.x() * m_scaleFactor + m_offset.x()),
        static_cast<int>(imagePoint.y() * m_scaleFactor + m_offset.y())
    );
}

void PCBImageView::updateScaleFactor() {
    if (m_image.empty()) {
        m_scaleFactor = 1.0;
        return;
    }
    
    // Fit image within widget with some margin
    int margin = 20;
    double widthRatio = static_cast<double>(width() - 2 * margin) / m_image.cols;
    double heightRatio = static_cast<double>(height() - 2 * margin) / m_image.rows;
    
    m_scaleFactor = std::min(widthRatio, heightRatio);
    
    // Don't upscale beyond 100%
    if (m_scaleFactor > 1.0) {
        m_scaleFactor = 1.0;
    }
    
    // Minimum scale
    if (m_scaleFactor < 0.1) {
        m_scaleFactor = 0.1;
    }
}

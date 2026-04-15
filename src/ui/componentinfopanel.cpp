#include "ui/componentinfopanel.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QGroupBox>
#include <QFrame>

ComponentInfoPanel::ComponentInfoPanel(QWidget *parent)
    : QWidget(parent)
    , m_currentComponent(nullptr)
{
    setupUI();
}

void ComponentInfoPanel::setupUI() {
    setMinimumWidth(250);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    // Title
    QLabel *titleLabel = new QLabel("Component Information");
    QFont titleFont = titleLabel->font();
    titleFont.setBold(true);
    titleFont.setPointSize(10);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(line);
    
    // Shape info group
    QGroupBox *shapeGroup = new QGroupBox("Shape Properties");
    QVBoxLayout *shapeLayout = new QVBoxLayout(shapeGroup);
    
    m_shapeLabel = new QLabel("Shape: -");
    m_aspectRatioLabel = new QLabel("Aspect Ratio: -");
    m_circularityLabel = new QLabel("Circularity: -");
    
    shapeLayout->addWidget(m_shapeLabel);
    shapeLayout->addWidget(m_aspectRatioLabel);
    shapeLayout->addWidget(m_circularityLabel);
    shapeLayout->addStretch();
    
    mainLayout->addWidget(shapeGroup);
    
    // Size info group
    QGroupBox *sizeGroup = new QGroupBox("Size Properties");
    QVBoxLayout *sizeLayout = new QVBoxLayout(sizeGroup);
    
    m_sizeLabel = new QLabel("Size: - x - px");
    m_areaLabel = new QLabel("Area: - px²");
    
    sizeLayout->addWidget(m_sizeLabel);
    sizeLayout->addWidget(m_areaLabel);
    sizeLayout->addStretch();
    
    mainLayout->addWidget(sizeGroup);
    
    // Color info group
    QGroupBox *colorGroup = new QGroupBox("Color Properties");
    QVBoxLayout *colorLayout = new QVBoxLayout(colorGroup);
    
    m_colorLabel = new QLabel("Color: RGB(-, -, -)");
    
    colorLayout->addWidget(m_colorLabel);
    colorLayout->addStretch();
    
    mainLayout->addWidget(colorGroup);
    
    // Details text
    QLabel *detailsLabel = new QLabel("Detailed Parameters:");
    mainLayout->addWidget(detailsLabel);
    
    m_detailsText = new QTextEdit();
    m_detailsText->setReadOnly(true);
    m_detailsText->setMaximumHeight(150);
    m_detailsText->setFont(QFont("Courier New", 8));
    
    mainLayout->addWidget(m_detailsText);
    
    mainLayout->addStretch();
    
    setLayout(mainLayout);
}

void ComponentInfoPanel::setReferenceComponent(const Component* component) {
    m_currentComponent = component;
    updateDisplay();
}

void ComponentInfoPanel::updateDisplay() {
    if (!m_currentComponent) {
        clear();
        return;
    }
    
    const ComponentParameters& params = m_currentComponent->getParameters();
    
    // Shape properties
    QString shapeText;
    switch (params.shapeType) {
        case ComponentParameters::ShapeType::Rectangle:
            shapeText = "Rectangle";
            break;
        case ComponentParameters::ShapeType::Circle:
            shapeText = "Circle";
            break;
        case ComponentParameters::ShapeType::Ellipse:
            shapeText = "Ellipse";
            break;
        case ComponentParameters::ShapeType::Polygon:
            shapeText = "Polygon";
            break;
        default:
            shapeText = "Unknown";
            break;
    }
    
    m_shapeLabel->setText(QString("Shape: %1").arg(shapeText));
    m_aspectRatioLabel->setText(QString("Aspect Ratio: %1")
                                .arg(params.aspectRatio, 0, 'f', 2));
    m_circularityLabel->setText(QString("Circularity: %1")
                                .arg(params.circularity, 0, 'f', 3));
    
    // Size properties
    m_sizeLabel->setText(QString("Size: %1 x %2 px")
                         .arg(params.boundingBoxSize.width(), 0, 'f', 1)
                         .arg(params.boundingBoxSize.height(), 0, 'f', 1));
    m_areaLabel->setText(QString("Area: %1 px²")
                         .arg(params.area, 0, 'f', 1));
    
    // Color properties
    m_colorLabel->setText(QString("Color: RGB(%1, %2, %3)")
                          .arg(params.primaryColor.red())
                          .arg(params.primaryColor.green())
                          .arg(params.primaryColor.blue()));
    
    // Detailed parameters
    m_detailsText->setText(params.toString());
}

void ComponentInfoPanel::clear() {
    m_currentComponent = nullptr;
    
    m_shapeLabel->setText("Shape: -");
    m_aspectRatioLabel->setText("Aspect Ratio: -");
    m_circularityLabel->setText("Circularity: -");
    m_sizeLabel->setText("Size: - x - px");
    m_areaLabel->setText("Area: - px²");
    m_colorLabel->setText("Color: RGB(-, -, -)");
    m_detailsText->clear();
}

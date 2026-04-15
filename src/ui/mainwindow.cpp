#include "ui/mainwindow.h"
#include "ui/pcbimageview.h"
#include "ui/componentinfopanel.h"
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QDockWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QStyleFactory>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_ui(nullptr)
    , m_imageView(nullptr)
    , m_infoPanel(nullptr)
    , m_colorTolerance(30)
    , m_sizeTolerance(0.2)
    , m_shapeTolerance(0.15)
    , m_statusLabel(nullptr)
    , m_componentCountLabel(nullptr)
{
    setupUI();
}

MainWindow::~MainWindow() {
    delete m_imageView;
    delete m_infoPanel;
}

void MainWindow::setupUI() {
    setWindowTitle("PCB Tracing - Component Matcher");
    setMinimumSize(1024, 768);
    
    applyDelphiStyle();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    setupDockPanels();
    
    // Create central image view
    m_imageView = new PCBImageView(this);
    setCentralWidget(m_imageView);
    
    // Connect signals
    connect(m_imageView, &PCBImageView::componentSelected,
            this, &MainWindow::onComponentSelected);
}

void MainWindow::applyDelphiStyle() {
    // Apply classic Windows style similar to Delphi 7
    setStyle(QStyleFactory::create("Windows"));
    
    // Set classic color scheme
    setPalette(QPalette(QColor(240, 240, 240)));
    
    // Use system font
    setFont(QFont("Tahoma", 8));
}

void MainWindow::setupMenuBar() {
    QMenuBar *menuBar = this->menuBar();
    
    // File menu
    QMenu *fileMenu = menuBar->addMenu("&File");
    
    QAction *openAction = fileMenu->addAction("&Open Image...");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, 
            this, &MainWindow::onActionOpenImage);
    
    QAction *saveAction = fileMenu->addAction("&Save Image...");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, 
            this, &MainWindow::onActionSaveImage);
    
    fileMenu->addSeparator();
    
    QAction *exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, 
            this, &MainWindow::onActionExit);
    
    // Processing menu
    QMenu *processMenu = menuBar->addMenu("&Processing");
    
    QAction *detectAction = processMenu->addAction("&Detect Components");
    detectAction->setShortcut(QKeySequence(Qt::CTRL + Qt::Key_D));
    connect(detectAction, &QAction::triggered, 
            this, &MainWindow::onActionDetectComponents);
    
    QAction *clearAction = processMenu->addAction("&Clear Markings");
    clearAction->setShortcut(QKeySequence(Qt::CTRL + Qt::Key_L));
    connect(clearAction, &QAction::triggered, 
            this, &MainWindow::onActionClearMarkings);
    
    // Help menu
    QMenu *helpMenu = menuBar->addMenu("&Help");
    
    QAction *aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "About PCB Tracing",
            "PCB Tracing - Component Matcher\n\n"
            "A tool for detecting and matching PCB components\n"
            "based on visual characteristics.\n\n"
            "Built with C++, Qt, and OpenCV");
    });
}

void MainWindow::setupToolBar() {
    QToolBar *toolBar = addToolBar("Main Toolbar");
    toolBar->setMovable(false);
    toolBar->setIconSize(QSize(24, 24));
    
    QAction *openAction = toolBar->addAction("Open");
    openAction->setToolTip("Open Image (Ctrl+O)");
    connect(openAction, &QAction::triggered, 
            this, &MainWindow::onActionOpenImage);
    
    QAction *saveAction = toolBar->addAction("Save");
    saveAction->setToolTip("Save Image (Ctrl+S)");
    connect(saveAction, &QAction::triggered, 
            this, &MainWindow::onActionSaveImage);
    
    toolBar->addSeparator();
    
    QAction *detectAction = toolBar->addAction("Detect");
    detectAction->setToolTip("Detect Components (Ctrl+D)");
    connect(detectAction, &QAction::triggered, 
            this, &MainWindow::onActionDetectComponents);
    
    QAction *clearAction = toolBar->addAction("Clear");
    clearAction->setToolTip("Clear Markings (Ctrl+L)");
    connect(clearAction, &QAction::triggered, 
            this, &MainWindow::onActionClearMarkings);
}

void MainWindow::setupStatusBar() {
    QStatusBar *statusBar = this->statusBar();
    
    m_statusLabel = new QLabel("Ready");
    statusBar->addWidget(m_statusLabel, 1);
    
    m_componentCountLabel = new QLabel("Components: 0 | Matched: 0");
    statusBar->addPermanentWidget(m_componentCountLabel);
}

void MainWindow::setupDockPanels() {
    // Component Info Panel
    QDockWidget *infoDock = new QDockWidget("Component Information", this);
    infoDock->setFeatures(QDockWidget::DockWidgetMovable | 
                         QDockWidget::DockWidgetFloatable);
    infoDock->setAllowedAreas(Qt::RightDockWidgetArea | Qt::LeftDockWidgetArea);
    
    m_infoPanel = new ComponentInfoPanel(infoDock);
    infoDock->setWidget(m_infoPanel);
    
    addDockWidget(Qt::RightDockWidgetArea, infoDock);
    
    // Settings Panel
    QDockWidget *settingsDock = new QDockWidget("Matching Settings", this);
    settingsDock->setFeatures(QDockWidget::DockWidgetMovable | 
                             QDockWidget::DockWidgetFloatable);
    settingsDock->setAllowedAreas(Qt::RightDockWidgetArea | Qt::LeftDockWidgetArea);
    
    QWidget *settingsWidget = new QWidget(settingsDock);
    QVBoxLayout *layout = new QVBoxLayout(settingsWidget);
    
    // Color tolerance slider
    QLabel *colorLabel = new QLabel("Color Tolerance:");
    QSlider *colorSlider = new QSlider(Qt::Horizontal);
    colorSlider->setRange(0, 100);
    colorSlider->setValue(m_colorTolerance);
    connect(colorSlider, &QSlider::valueChanged, [this](int value) {
        m_colorTolerance = value;
        onToleranceChanged();
    });
    
    // Size tolerance slider
    QLabel *sizeLabel = new QLabel("Size Tolerance:");
    QSlider *sizeSlider = new QSlider(Qt::Horizontal);
    sizeSlider->setRange(0, 50);
    sizeSlider->setValue(static_cast<int>(m_sizeTolerance * 100));
    connect(sizeSlider, &QSlider::valueChanged, [this](int value) {
        m_sizeTolerance = value / 100.0;
        onToleranceChanged();
    });
    
    // Shape tolerance slider
    QLabel *shapeLabel = new QLabel("Shape Tolerance:");
    QSlider *shapeSlider = new QSlider(Qt::Horizontal);
    shapeSlider->setRange(0, 50);
    shapeSlider->setValue(static_cast<int>(m_shapeTolerance * 100));
    connect(shapeSlider, &QSlider::valueChanged, [this](int value) {
        m_shapeTolerance = value / 100.0;
        onToleranceChanged();
    });
    
    layout->addWidget(colorLabel);
    layout->addWidget(colorSlider);
    layout->addWidget(sizeLabel);
    layout->addWidget(sizeSlider);
    layout->addWidget(shapeLabel);
    layout->addWidget(shapeSlider);
    layout->addStretch();
    
    settingsWidget->setLayout(layout);
    settingsDock->setWidget(settingsWidget);
    
    addDockWidget(Qt::RightDockWidgetArea, settingsDock);
}

void MainWindow::onActionOpenImage() {
    QString filePath = QFileDialog::getOpenFileName(
        this, "Open PCB Image", "",
        "Images (*.png *.jpg *.jpeg *.bmp *.tiff);;All Files (*)");
    
    if (filePath.isEmpty()) {
        return;
    }
    
    m_currentImage = m_imageProcessor.loadImage(filePath);
    
    if (m_currentImage.empty()) {
        QMessageBox::warning(this, "Error", "Failed to load image");
        return;
    }
    
    m_imageView->setImage(m_currentImage);
    m_components.clear();
    
    updateStatusBar(QString("Loaded: %1").arg(QFileInfo(filePath).fileName()));
    updateComponentInfo();
}

void MainWindow::onActionSaveImage() {
    if (m_currentImage.empty()) {
        QMessageBox::warning(this, "Warning", "No image to save");
        return;
    }
    
    QString filePath = QFileDialog::getSaveFileName(
        this, "Save PCB Image", "",
        "PNG Images (*.png);;JPEG Images (*.jpg);;All Files (*)");
    
    if (filePath.isEmpty()) {
        return;
    }
    
    // Draw markings on image
    cv::Mat markedImage = m_detector.drawMarkings(m_currentImage, m_components);
    
    if (m_imageProcessor.saveImage(markedImage, filePath)) {
        updateStatusBar(QString("Saved: %1").arg(QFileInfo(filePath).fileName()));
    } else {
        QMessageBox::warning(this, "Error", "Failed to save image");
    }
}

void MainWindow::onActionExit() {
    close();
}

void MainWindow::onActionDetectComponents() {
    if (m_currentImage.empty()) {
        QMessageBox::warning(this, "Warning", "No image loaded");
        return;
    }
    
    updateStatusBar("Detecting components...");
    QApplication::processEvents();
    
    m_components = m_detector.detectComponents(m_currentImage);
    
    m_imageView->setComponents(m_components);
    
    int count = static_cast<int>(m_components.size());
    updateStatusBar(QString("Detected %1 components").arg(count));
    updateComponentInfo();
}

void MainWindow::onActionClearMarkings() {
    m_detector.clearMarkings(m_components);
    m_imageView->update();
    
    updateStatusBar("Markings cleared");
    updateComponentInfo();
}

void MainWindow::onToleranceChanged() {
    if (!m_components.empty()) {
        int matched = m_detector.markMatchingComponents(
            m_components, m_colorTolerance, m_sizeTolerance, m_shapeTolerance);
        
        m_imageView->update();
        updateStatusBar(QString("Matched %1 components").arg(matched));
        updateComponentInfo();
    }
}

void MainWindow::onComponentSelected(const QPointF& point) {
    if (m_components.empty()) {
        return;
    }
    
    int index = m_detector.markReferenceComponent(m_components, point);
    
    if (index >= 0) {
        // Automatically mark matching components
        int matched = m_detector.markMatchingComponents(
            m_components, m_colorTolerance, m_sizeTolerance, m_shapeTolerance);
        
        m_imageView->update();
        updateStatusBar(QString("Reference set. Found %1 matching components").arg(matched));
        updateComponentInfo();
    }
}

void MainWindow::updateStatusBar(const QString& message) {
    if (m_statusLabel) {
        m_statusLabel->setText(message);
    }
}

void MainWindow::updateComponentInfo() {
    if (m_infoPanel) {
        Component* reference = m_detector.getReferenceComponent(m_components);
        m_infoPanel->setReferenceComponent(reference);
        
        int total = static_cast<int>(m_components.size());
        int matched = m_detector.getMatchedCount(m_components);
        
        if (m_componentCountLabel) {
            m_componentCountLabel->setText(
                QString("Components: %1 | Matched: %2").arg(total).arg(matched));
        }
    }
}

void MainWindow::processImage() {
    if (!m_currentImage.empty()) {
        m_imageView->setImage(m_currentImage);
    }
}

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include "models/component.h"
#include "opencv/imageprocessor.h"
#include "opencv/componentdetector.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class PCBImageView;
class ComponentInfoPanel;

/**
 * @brief Main application window with Delphi 7 Borland-style layout
 * Features classic menu bar, toolbar, status bar, and dockable panels
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief Constructor
     * @param parent Parent widget
     */
    explicit MainWindow(QWidget *parent = nullptr);
    
    /**
     * @brief Destructor
     */
    ~MainWindow();

private slots:
    /**
     * @brief Handle file open action
     */
    void onActionOpenImage();
    
    /**
     * @brief Handle file save action
     */
    void onActionSaveImage();
    
    /**
     * @brief Handle exit action
     */
    void onActionExit();
    
    /**
     * @brief Handle component detection
     */
    void onActionDetectComponents();
    
    /**
     * @brief Handle clear markings
     */
    void onActionClearMarkings();
    
    /**
     * @brief Handle tolerance settings changed
     */
    void onToleranceChanged();
    
    /**
     * @brief Handle component selection in image view
     * @param point Clicked point
     */
    void onComponentSelected(const QPointF& point);
    
    /**
     * @brief Update status bar
     * @param message Status message
     */
    void updateStatusBar(const QString& message);

private:
    /**
     * @brief Setup UI with Delphi 7 style
     */
    void setupUI();
    
    /**
     * @brief Setup menu bar
     */
    void setupMenuBar();
    
    /**
     * @brief Setup toolbar
     */
    void setupToolBar();
    
    /**
     * @brief Setup status bar
     */
    void setupStatusBar();
    
    /**
     * @brief Setup dock panels
     */
    void setupDockPanels();
    
    /**
     * @brief Apply Delphi 7 style palette
     */
    void applyDelphiStyle();
    
    /**
     * @brief Process current image
     */
    void processImage();
    
    /**
     * @brief Update component info panel
     */
    void updateComponentInfo();

private:
    Ui::MainWindow *m_ui;              ///< UI object
    PCBImageView *m_imageView;         ///< Custom image view widget
    ComponentInfoPanel *m_infoPanel;   ///< Component information panel
    
    ImageProcessor m_imageProcessor;   ///< Image processing utility
    ComponentDetector m_detector;      ///< Component detection utility
    
    cv::Mat m_currentImage;            ///< Current loaded image
    std::vector<Component> m_components; ///< Detected components
    
    int m_colorTolerance;              ///< Color matching tolerance
    double m_sizeTolerance;            ///< Size matching tolerance
    double m_shapeTolerance;           ///< Shape matching tolerance
    
    QLabel *m_statusLabel;             ///< Status bar label
    QLabel *m_componentCountLabel;     ///< Component count label
};

#endif // MAINWINDOW_H

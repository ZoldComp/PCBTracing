#ifndef COMPONENTINFOPANEL_H
#define COMPONENTINFOPANEL_H

#include <QWidget>
#include "models/component.h"

/**
 * @brief Panel displaying component information
 * Shows details about selected/reference components
 */
class ComponentInfoPanel : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Constructor
     * @param parent Parent widget
     */
    explicit ComponentInfoPanel(QWidget *parent = nullptr);
    
    /**
     * @brief Set reference component to display
     * @param component Reference component
     */
    void setReferenceComponent(const Component* component);
    
    /**
     * @brief Clear displayed information
     */
    void clear();

private:
    /**
     * @brief Setup UI layout
     */
    void setupUI();
    
    /**
     * @brief Update displayed information
     */
    void updateDisplay();

private:
    QLabel *m_shapeLabel;         ///< Shape type label
    QLabel *m_sizeLabel;          ///< Size label
    QLabel *m_areaLabel;          ///< Area label
    QLabel *m_colorLabel;         ///< Color label
    QLabel *m_aspectRatioLabel;   ///< Aspect ratio label
    QLabel *m_circularityLabel;   ///< Circularity label
    QTextEdit *m_detailsText;     ///< Detailed info text
    
    const Component* m_currentComponent;  ///< Currently displayed component
};

#endif // COMPONENTINFOPANEL_H

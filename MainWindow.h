#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSplitter>
#include <QLabel>
#include <Qt3DExtras/Qt3DWindow>
#include "BrainHeatmapMaterial.h"
#include "LSLReceiver.h"
#include "SourceEstimator.h"
#include "EEGGraphWidget.h"
#include <Qt3DCore/QTransform>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupUi();
    Qt3DCore::QEntity* createScene(Qt3DRender::QCamera *camera);

    Qt3DExtras::Qt3DWindow *m_view;
    BrainHeatmapMaterial *m_heatmapMat;
    Qt3DCore::QTransform *m_brainTransform;
    
    QSplitter *m_centralSplitter;

    LSLReceiver *m_lslThread;
    SourceEstimator *m_estimator;
    EEGGraphWidget *m_eegWidget;
    GlobalPowerGraphWidget *m_powerWidget;
    
    QLabel *m_lblStatus;
    QLabel *m_lblRegionsHtml;
};

#endif // MAINWINDOW_H
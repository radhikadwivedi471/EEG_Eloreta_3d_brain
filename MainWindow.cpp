#include "MainWindow.h"
#include "BrainRotator.h"
#include "Config.h"

#include <QDockWidget>
#include <QTabWidget>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QStatusBar>
#include <Qt3DCore/QTransform>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QCameraLens>
#include <Qt3DRender/QMesh>
#include <Qt3DExtras/QForwardRenderer> 
#include <QCoreApplication> 

extern const QString DARK_THEME_QSS;
PreprocessingConfig globalConfig; 

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), m_heatmapMat(nullptr), m_brainTransform(nullptr) {
    setWindowTitle("NeuroTech 3D Brain Visualizer Pro");
    resize(1600, 900);
    
    m_view = new Qt3DExtras::Qt3DWindow();
    m_view->defaultFrameGraph()->setClearColor(QColor("#0d0f15"));

    Qt3DRender::QCamera *camera = m_view->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(0, 0, 350.0f)); 
    camera->setViewCenter(QVector3D(0, 0, 0));

    Qt3DCore::QEntity *scene = createScene(camera);
    BrainRotator *rotator = new BrainRotator(m_brainTransform, m_view);
    m_view->installEventFilter(rotator);
    m_view->setRootEntity(scene);

    m_centralSplitter = new QSplitter(Qt::Vertical, this);
    QWidget *centralContainer = QWidget::createWindowContainer(m_view);
    m_centralSplitter->addWidget(centralContainer);
    
    setCentralWidget(m_centralSplitter);

    m_estimator = new SourceEstimator(m_heatmapMat);

    setupUi();

    m_lslThread = new LSLReceiver();

    // Note: Ensuring the wire matches the upgraded EEGGraphWidget!
    connect(m_lslThread, &LSLReceiver::newDataReceived, m_estimator, &SourceEstimator::processEEGData, Qt::QueuedConnection);
    connect(m_lslThread, &LSLReceiver::newDataReceived, m_eegWidget, &EEGGraphWidget::addSample, Qt::QueuedConnection);
    connect(m_lslThread, &LSLReceiver::newDataReceived, m_powerWidget, &GlobalPowerGraphWidget::addSample, Qt::QueuedConnection);
    
    connect(m_lslThread, &LSLReceiver::statusUpdate, this, [this](const QString& msg){
        m_lblStatus->setText(msg);
        m_lblStatus->setStyleSheet(msg.contains("Connected") ? "color: #00e5ff; font-weight: bold; padding-left: 10px;" : "color: #ff4444; font-weight: bold; padding-left: 10px;");
    });
    connect(m_estimator, &SourceEstimator::topRegionsUpdated, m_lblRegionsHtml, &QLabel::setText);

    m_lslThread->start();
}

MainWindow::~MainWindow() {
    m_lslThread->requestInterruption();
    m_lslThread->wait();
    delete m_lslThread;
    delete m_estimator;
}



Qt3DCore::QEntity* MainWindow::createScene(Qt3DRender::QCamera *) {
    Qt3DCore::QEntity *rootEntity = new Qt3DCore::QEntity;
    m_heatmapMat = new BrainHeatmapMaterial(rootEntity);
    Qt3DCore::QEntity *brainContainer = new Qt3DCore::QEntity(rootEntity);
    m_brainTransform = new Qt3DCore::QTransform(brainContainer);
    brainContainer->addComponent(m_brainTransform);

    // 🚀 Dynamic Base Path
    QString basePath = QCoreApplication::applicationDirPath();

    Qt3DCore::QEntity *leftBrain = new Qt3DCore::QEntity(brainContainer);
    Qt3DRender::QMesh *leftBrainMesh = new Qt3DRender::QMesh(leftBrain);
    // 🚀 Update: Dynamic Left Brain Mesh Path
    leftBrainMesh->setSource(QUrl::fromLocalFile(basePath + "/lh.pial.obj")); 
    leftBrain->addComponent(leftBrainMesh);
    leftBrain->addComponent(m_heatmapMat); 

    Qt3DCore::QEntity *rightBrain = new Qt3DCore::QEntity(brainContainer);
    Qt3DRender::QMesh *rightBrainMesh = new Qt3DRender::QMesh(rightBrain);
    // 🚀 Update: Dynamic Right Brain Mesh Path
    rightBrainMesh->setSource(QUrl::fromLocalFile(basePath + "/rh.pial.obj")); 
    rightBrain->addComponent(rightBrainMesh);
    rightBrain->addComponent(m_heatmapMat); 

    return rootEntity;
}
void MainWindow::setupUi() {
    m_powerWidget = new GlobalPowerGraphWidget();
    m_powerWidget->setMaximumHeight(200); 
    
    m_centralSplitter->addWidget(m_powerWidget);
    m_centralSplitter->setStretchFactor(0, 10); 
    m_centralSplitter->setStretchFactor(1, 1); 

    QDockWidget *graphDock = new QDockWidget("Raw EEG Streaming", this);
    graphDock->setAllowedAreas(Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea);
    m_eegWidget = new EEGGraphWidget();
    m_eegWidget->setMinimumWidth(350);
    graphDock->setWidget(m_eegWidget);
    addDockWidget(Qt::RightDockWidgetArea, graphDock);

    QDockWidget *controlsDock = new QDockWidget("System Controls", this);
    controlsDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    QWidget *controlsWidget = new QWidget();
    QVBoxLayout *controlsLayout = new QVBoxLayout(controlsWidget);

    QTabWidget *tabWidget = new QTabWidget();
    
    // --- DSP Filters Tab ---
    QWidget *dspTab = new QWidget();
    QVBoxLayout *dspLayout = new QVBoxLayout(dspTab);
    QGroupBox *grpFilters = new QGroupBox("Real-time Filters");
    QVBoxLayout *grpLayout = new QVBoxLayout(grpFilters);
    
    QCheckBox *chkHighPass = new QCheckBox("High-Pass (1.0 Hz)"); chkHighPass->setChecked(globalConfig.enableHighPass); connect(chkHighPass, &QCheckBox::toggled, [](bool checked) { globalConfig.enableHighPass = checked; });
    QCheckBox *chkLowPass = new QCheckBox("Low-Pass (40.0 Hz)"); chkLowPass->setChecked(globalConfig.enableLowPass); connect(chkLowPass, &QCheckBox::toggled, [](bool checked) { globalConfig.enableLowPass = checked; });
    QCheckBox *chkNotch = new QCheckBox("Notch Filter (50 Hz)"); chkNotch->setChecked(globalConfig.enableNotch); connect(chkNotch, &QCheckBox::toggled, [](bool checked) { globalConfig.enableNotch = checked; });
    QCheckBox *chkCAR = new QCheckBox("Robust CAR (Average Ref)"); chkCAR->setChecked(globalConfig.enableCAR); connect(chkCAR, &QCheckBox::toggled, [](bool checked) { globalConfig.enableCAR = checked; });
    
    grpLayout->addWidget(chkHighPass); grpLayout->addWidget(chkLowPass);
    grpLayout->addWidget(chkNotch); grpLayout->addWidget(chkCAR);
    dspLayout->addWidget(grpFilters); dspLayout->addStretch();
    
    // --- 3D Render Tab ---
    QWidget *renderTab = new QWidget();
    QVBoxLayout *renderLayout = new QVBoxLayout(renderTab);

    // --- UPGRADE: Quick Anatomical Rotation Feature ---
    QGroupBox *grpRotation = new QGroupBox("Anatomical Orientation");
    QVBoxLayout *rotLayout = new QVBoxLayout(grpRotation);
    QComboBox *cbRotation = new QComboBox();
    cbRotation->addItems({
        "Free / Manual Rotation", 
        "Parietal View (Top)", 
        "Frontal View (Front)", 
        "Occipital View (Back)", 
        "Left Temporal (Left Side)", 
        "Right Temporal (Right Side)"
    });
    cbRotation->setStyleSheet("QComboBox { background-color: #1a1e29; color: #00e5ff; border: 1px solid #3b4252; padding: 5px; border-radius: 4px; font-weight: bold; }");
    
    connect(cbRotation, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int index) {
        if (!m_brainTransform) return;
        switch(index) {
            case 1: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(0, 0, 0)); break;
            
            // 🚀 FIX 1: Swapped 180 degrees for Frontal and Occipital
            case 2: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, 180, 0)); break; // Frontal View (Aage)
            case 3: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, 0, 0)); break;   // Occipital View (Peechhe)
            
            // 🚀 FIX 2: Swapped Left and Right Temporal mathematically
            case 4: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, 90, 0)); break;  // Left Temporal
            case 5: m_brainTransform->setRotation(QQuaternion::fromEulerAngles(-90, -90, 0)); break; // Right Temporal
        }
    });
    rotLayout->addWidget(cbRotation);
    renderLayout->addWidget(grpRotation);
    
    // --- Existing Visualization Options ---
    QCheckBox *chkTransparent = new QCheckBox("Transparent Cortex");
    connect(chkTransparent, &QCheckBox::toggled, [this](bool checked) { if (m_heatmapMat) m_heatmapMat->setTransparent(checked); });
    renderLayout->addWidget(chkTransparent); 
    
    QCheckBox *chkGrey = new QCheckBox("Grey Brain Base");
    connect(chkGrey, &QCheckBox::toggled, [this](bool checked) { if (m_heatmapMat) m_heatmapMat->setBaseColor(checked ? QVector3D(0.4f, 0.4f, 0.4f) : QVector3D(0.2f, 0.02f, 0.02f)); });
    renderLayout->addWidget(chkGrey);
    
    QLabel *lblLegendTitle = new QLabel("Activity Color Scale:");
    lblLegendTitle->setStyleSheet("color: #8a94a6; margin-top: 15px; font-weight: bold;");
    QLabel *lblLegendBar = new QLabel();
    lblLegendBar->setFixedHeight(12);
    lblLegendBar->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #12141c, stop:0.3 #004488, stop:0.5 #00e5ff, stop:0.8 #ffaa00, stop:1 #ff4444); border: 1px solid #2a2e3d; border-radius: 2px;");
    QHBoxLayout *legendLabels = new QHBoxLayout();
    QLabel *lblLow = new QLabel("Low Power"); lblLow->setStyleSheet("color: #666; font-size: 10px;");
    QLabel *lblHigh = new QLabel("High Power"); lblHigh->setStyleSheet("color: #666; font-size: 10px;");
    lblHigh->setAlignment(Qt::AlignRight);
    legendLabels->addWidget(lblLow); legendLabels->addWidget(lblHigh);
    
    renderLayout->addWidget(lblLegendTitle); renderLayout->addWidget(lblLegendBar); renderLayout->addLayout(legendLabels);
    renderLayout->addStretch();

    tabWidget->addTab(dspTab, "Signal Preprocessing"); 
    tabWidget->addTab(renderTab, "3D Render");
    
    controlsLayout->addWidget(tabWidget); controlsDock->setWidget(controlsWidget);
    addDockWidget(Qt::LeftDockWidgetArea, controlsDock);

    QDockWidget *analyticsDock = new QDockWidget("Source Activation", this);
    m_lblRegionsHtml = new QLabel("<span style='color: #8a94a6;'>Waiting for LSL stream...</span>");
    m_lblRegionsHtml->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_lblRegionsHtml->setMargin(10);
    
    // --- NEW: Lock the text panel's size and stop the splitter from crushing the brain ---
    m_lblRegionsHtml->setMinimumSize(250, 450);          
    m_centralSplitter->setChildrenCollapsible(false);    
    
    analyticsDock->setWidget(m_lblRegionsHtml);
    addDockWidget(Qt::LeftDockWidgetArea, analyticsDock);
    splitDockWidget(controlsDock, analyticsDock, Qt::Vertical);

    QStatusBar *sb = statusBar();
    m_lblStatus = new QLabel("🔴 LSL: Waiting for stream...");
    QLabel *lblMath = new QLabel("⚡ Matrix: sLORETA Applied");
    m_lblStatus->setStyleSheet("color: #ffaa00; font-weight: bold; padding-left: 10px;");
    lblMath->setStyleSheet("color: #666666; padding-right: 10px;");
    sb->addWidget(m_lblStatus); sb->addPermanentWidget(lblMath);
}
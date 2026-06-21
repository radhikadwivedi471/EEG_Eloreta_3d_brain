
#include "MainWindow.h"
#include "LiveAmpWidget.h"
#include "Config.h"

#include <QApplication>
#include <QSurfaceFormat>

// --- FIX: Reverted to solid color fill for checkboxes to guarantee rendering ---
const QString DARK_THEME_QSS = R"(
    QMainWindow, QWidget { background-color: #12141c; color: #e0e0e0; font-family: 'Segoe UI', Arial, sans-serif; }
    QDockWidget { font-weight: bold; font-size: 13px; color: #00e5ff; border: 1px solid #2a2e3d; }
    QDockWidget::title { background-color: #1a1e29; padding: 8px; text-align: center; }
    QGroupBox { border: 1px solid #2a2e3d; border-radius: 4px; margin-top: 15px; font-weight: bold; color: #8a94a6; }
    QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px 0 3px; }
    QCheckBox { spacing: 8px; padding: 4px; color: #b0b0b0; }
    
    /* 1. Draw the native box so it NEVER disappears */
    QCheckBox::indicator { 
        width: 18px; 
        height: 18px; 
        border: 2px solid #3b4252; 
        border-radius: 3px; 
        background-color: #1a1e29; 
    }
    
    /* Highlight the box border when hovered */
    QCheckBox::indicator:hover { 
        border: 2px solid #5c6370; 
    }
    
    /* 2. When checked, completely color the box */
    QCheckBox::indicator:checked { 
        background-color: #00e5ff; 
        border: 2px solid #00e5ff; 
    }
    
    QStatusBar { background-color: #0d0f15; color: #a3a3a3; border-top: 1px solid #2a2e3d; }
    QTabWidget::pane { border: 1px solid #2a2e3d; }
    QTabBar::tab { background: #1a1e29; color: #8a94a6; padding: 8px 15px; border-top-left-radius: 4px; border-top-right-radius: 4px; }
    QTabBar::tab:selected { background: #2a2e3d; color: #ffffff; border-bottom: 2px solid #00e5ff; }
)";

int main(int argc, char *argv[]) {
    // 1. Force OpenGL for Qt3D compatibility
    qputenv("QSG_RHI_BACKEND", "opengl");
    qputenv("QT3D_RENDERER", "opengl");
    QCoreApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
    
    QApplication app(argc, argv); 
    
    // 2. Register custom types and apply dark theme
    qRegisterMetaType<QVector<float>>("QVector<float>");
    app.setStyleSheet(DARK_THEME_QSS);

    // 3. Create and show the Hardware Setup Window FIRST
    LiveAmpWidget *hardwareLauncher = new LiveAmpWidget();
    hardwareLauncher->setWindowTitle("NeuroTech - Hardware Setup & Streamer");
    hardwareLauncher->resize(450, 600);
    hardwareLauncher->show();

    // 4. Create the 3D MainWindow (but keep it hidden in the background!)
    MainWindow *mainWindow = new MainWindow();

    // 5. Connect the Launch Button to the 3D Window
    QObject::connect(hardwareLauncher, &LiveAmpWidget::launch3DBrain, [mainWindow, hardwareLauncher]() {
        mainWindow->show();
        
        // Optional: If you want the setup screen to close after launching 3D, uncomment the line below:
        // hardwareLauncher->hide(); 
    });

    return app.exec();
}
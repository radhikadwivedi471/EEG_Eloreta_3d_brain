#ifndef BRAINROTATOR_H
#define BRAINROTATOR_H

#include <QObject>
#include <Qt3DCore/QTransform>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QQuaternion>

class BrainRotator : public QObject {
    Q_OBJECT
public:
    BrainRotator(Qt3DCore::QTransform *transform, QObject *parent = nullptr) 
        : QObject(parent), m_transform(transform) {}
protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (event->type() == QEvent::MouseButtonPress) {
            m_lastPos = static_cast<QMouseEvent *>(event)->pos();
            return true;
        } else if (event->type() == QEvent::MouseMove) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->buttons() & Qt::LeftButton) {
                QPoint delta = mouseEvent->pos() - m_lastPos;
                m_lastPos = mouseEvent->pos();
                
                // --- UPGRADE 2A: Reduced sensitivity from 0.5f to 0.15f ---
                // This makes the rotation much smoother and stops the "jumping" lag
                float sensitivity = 0.15f; 
                QQuaternion yRot = QQuaternion::fromAxisAndAngle(QVector3D(0, 1, 0), delta.x() * sensitivity);
                QQuaternion xRot = QQuaternion::fromAxisAndAngle(QVector3D(1, 0, 0), delta.y() * sensitivity);
                
                // --- UPGRADE 2B: Normalize the Quaternion ---
                // Prevents floating-point math drift that causes Qt3D transforms to stutter
                QQuaternion newRot = yRot * xRot * m_transform->rotation();
                newRot.normalize(); 
                m_transform->setRotation(newRot);
                
                return true;
            }
        } else if (event->type() == QEvent::Wheel) {
            float scaleDelta = (static_cast<QWheelEvent *>(event)->angleDelta().y() > 0) ? 1.1f : 0.9f;
            float newScale = m_transform->scale() * scaleDelta;
            
            // --- UPGRADE 2C: Clamp the Zoom scale ---
            // Prevents the user from zooming in too far, breaking the camera clipping plane
            if (newScale >= 0.2f && newScale <= 5.0f) {
                m_transform->setScale(newScale);
            }
            return true;
        }
        return false;
    }
private:
    QPoint m_lastPos;
    Qt3DCore::QTransform *m_transform;
};

#endif // BRAINROTATOR_H
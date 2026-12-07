#include "WindowMain.h"
#include "Appl/ApplUtils/Timer/Timer.h"

#include <QLinearGradient>
#include <QRadialGradient>
#include <QMouseEvent>
#include <QMap>
#include <QRectF>

namespace HMI
{

  const QMap<WindowMain::WindowType, QPair<qint32, qint32>> WindowMain::windowSize =
  {
    { WindowMain::WindowType::Window_1920x1200, {1920, 1200} }
  };

  const QMap<WindowMain::WindowType, QPair<qint32, qint32>> WindowMain::windowPos =
  {
    { WindowMain::WindowType::Window_1920x1200, {0, 0} }
  };

  WindowMain::WindowMain(QWidget *parent,
                         const QString &bmpFolderPath,
                         const WindowType windowType)
    : QWidget(parent),
      bmpFolder{bmpFolderPath},
      windowType{windowType},
      state{WindowMain::State::Inactive}
  {
    setWindowTitle("TECMOR ACS-2");
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::BypassWindowManagerHint);
    setGeometry(windowPosGet().first, windowPosGet().second, windowSizeGet().first, windowSizeGet().second);
    setFixedSize(windowSizeGet().first, windowSizeGet().second);
    setMouseTracking(true);
    setAttribute(Qt::WA_OpaquePaintEvent);

    initBackgroundCache();
  }

  void WindowMain::paintEvent(QPaintEvent *event)
  {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);

    drawBackground(p);

    paintContent(p, event->rect());
  }

  void WindowMain::mousePressEvent(QMouseEvent *event)
  {
    Q_UNUSED(event)
  }

  void WindowMain::mouseReleaseEvent(QMouseEvent *event)
  {
    Q_UNUSED(event)
  }

  void WindowMain::mouseMoveEvent(QMouseEvent *event)
  {
    Q_UNUSED(event)
  }

  void WindowMain::paintContent(QPainter &p, const QRect &dirtyRect)
  {
    Q_UNUSED(p)
    Q_UNUSED(dirtyRect)
  }

  void WindowMain::showContent()
  {

  }

  void WindowMain::hideContent()
  {

  }

  void WindowMain::showWindow()
  {
    if (state != WindowMain::State::Active)
    {
      state = WindowMain::State::Active;
      showContent();
      showFullScreen();
      //show();
    }
  }

  void WindowMain::hideWindow()
  {
    if (state != WindowMain::State::Inactive)
    {
      state = WindowMain::State::Inactive;
      hideContent();

      ApplUtils::timerSingleShot(hideWindowDelay, this, [this]()
      {
        if (state == WindowMain::State::Inactive)
        {
          hide();
        }
      });
    }
  }

  QPair<qint32, qint32> WindowMain::windowSizeGet() const
  {
    return windowSize.value(windowType);
  }

  QPair<qint32, qint32> WindowMain::windowPosGet() const
  {
    return windowPos.value(windowType);
  }

  void WindowMain::drawBackground(QPainter &p)
  {
    p.drawPixmap(0, 0, backgroundCache);
  }

  void WindowMain::drawChassisPanel(QPainter &p, const QRectF &r, double radius, const QColor &borderColor)
  {
    QLinearGradient grad(r.topLeft(), r.bottomLeft());
    grad.setColorAt(0.0, QColor(24, 28, 36, 240));
    grad.setColorAt(1.0, QColor(15, 18, 24, 248));

    p.setPen(QPen(borderColor, 1.2));
    p.setBrush(grad);
    p.drawRoundedRect(r, radius, radius);
  }

  void WindowMain::drawTactileButton(QPainter &p, const QRectF &r, double radius, bool highlighted, const QColor &accentBorder)
  {
    QLinearGradient grad(r.topLeft(), r.bottomLeft());
    grad.setColorAt(0.0, QColor(0x1E232E));
    grad.setColorAt(1.0, QColor(0x14171F));

    p.setPen(QPen(highlighted ? accentBorder : QColor(255, 255, 255, 28), 1.3));
    p.setBrush(grad);
    p.drawRoundedRect(r, radius, radius);
  }

  void WindowMain::initBackgroundCache()
  {
    const QSize size(windowSizeGet().first, windowSizeGet().second);
    const double w = size.width();
    const double h = size.height();

    backgroundCache = QPixmap(size);

    QPainter cachePainter(&backgroundCache);
    cachePainter.setRenderHint(QPainter::Antialiasing, true);

    QLinearGradient bg(0.0, 0.0, 0.0, h);
    bg.setColorAt(0.0, QColor(0x101318));
    bg.setColorAt(1.0, QColor(0x0B0D11));
    cachePainter.fillRect(QRectF(0.0, 0.0, w, h), bg);

    QRadialGradient glowLeft(w * (592.0 / 1920.0), h * 0.54, w * (560.0 / 1920.0));
    glowLeft.setColorAt(0.0, QColor(56, 189, 248, 18));
    glowLeft.setColorAt(1.0, QColor(56, 189, 248, 0));
    cachePainter.fillRect(QRectF(0.0, 0.0, w, h), glowLeft);

    QRadialGradient glowRight(w * (1570.0 / 1920.0), h * 0.85, w * (520.0 / 1920.0));
    glowRight.setColorAt(0.0, QColor(245, 158, 11, 14));
    glowRight.setColorAt(1.0, QColor(245, 158, 11, 0));
    cachePainter.fillRect(QRectF(0.0, 0.0, w, h), glowRight);
  }

}

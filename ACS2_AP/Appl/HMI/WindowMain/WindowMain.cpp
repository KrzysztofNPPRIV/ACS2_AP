#include "WindowMain.h"

#include <QLinearGradient>
#include <QRadialGradient>
#include <QMouseEvent>
#include <QMap>
#include <QRectF>

namespace HMI
{
  std::weak_ptr<QPixmap> WindowMain::sharedBackgroundCache{};

  const QMap<WindowMain::WindowType, QPair<qint32, qint32>> WindowMain::windowSize =
  {
    { WindowMain::WindowType::Window_1920x1200, {1920, 1200} }
  };

  const QMap<WindowMain::WindowType, QPair<qint32, qint32>> WindowMain::windowPos =
  {
    { WindowMain::WindowType::Window_1920x1200, {0, 0} }
  };

  QMap<Parameters::ParametersAudio::OutputType, qint8> WindowMain::volume =
  {
    { Parameters::ParametersAudio::OutputType::Speakers, 0 },
    { Parameters::ParametersAudio::OutputType::Headphones, 0 }
  };

  bool WindowMain::mute = false;

  Parameters::ParametersAudio::OutputType WindowMain::output = Parameters::ParametersAudio::OutputType::Speakers;
  Parameters::ParametersAudio::InputType WindowMain::input = Parameters::ParametersAudio::InputType::TV;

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

    hideWindowTimer = ApplUtils::timerCyclic(this, [this]()
    {
      hideWindowTimer->stop();
      if (state == WindowMain::State::Inactive)
      {
        hide();
      }
    });
  }

  void WindowMain::paintEvent(QPaintEvent *event)
  {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);

    drawBackground(p, event->rect());

    paintContent(p, event->rect());
  }

  void WindowMain::mousePressEvent(QMouseEvent *event)
  {
    pressContent(event);
  }

  void WindowMain::mouseReleaseEvent(QMouseEvent *event)
  {
    releaseContent(event);
  }

  void WindowMain::mouseMoveEvent(QMouseEvent *event)
  {
    moveContent(event);
  }

  void WindowMain::wheelEvent(QWheelEvent *event)
  {
    wheelContent(event);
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

  void WindowMain::pressContent(QMouseEvent *event)
  {
    Q_UNUSED(event)
  }

  void WindowMain::releaseContent(QMouseEvent *event)
  {
    Q_UNUSED(event)
  }

  void WindowMain::moveContent(QMouseEvent *event)
  {
    Q_UNUSED(event)
  }

  void WindowMain::wheelContent(QWheelEvent *event)
  {
    Q_UNUSED(event)
  }

  qint8 WindowMain::volumeGet() const
  {
    return volume.value(output);
  }

  qint8 WindowMain::volumeGet(Parameters::ParametersAudio::OutputType output) const
  {
    return volume.value(output);
  }

  bool WindowMain::muteGet() const
  {
    return mute;
  }

  Parameters::ParametersAudio::OutputType WindowMain::outputGet() const
  {
    return output;
  }

  void WindowMain::showWindow()
  {
    if (state != WindowMain::State::Active)
    {
      if (hideWindowTimer != nullptr)
      {
        hideWindowTimer->stop();
      }

      state = WindowMain::State::Active;
      showFullScreen();
      showContent();
    }
  }

  void WindowMain::hideWindow()
  {
    if (state != WindowMain::State::Inactive)
    {
      state = WindowMain::State::Inactive;
      hideContent();

      if (hideWindowTimer != nullptr)
      {
        hideWindowTimer->start(hideWindowDelay);
      }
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

  void WindowMain::drawBackground(QPainter &p, const QRect &dirtyRect)
  {
    p.drawPixmap(dirtyRect, *backgroundCache, dirtyRect);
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
    backgroundCache = sharedBackgroundCache.lock();

    if (backgroundCache == nullptr)
    {
      const QSize size(windowSizeGet().first, windowSizeGet().second);
      const double w = size.width();
      const double h = size.height();

      backgroundCache = std::make_shared<QPixmap>(size);

      QPainter cachePainter(backgroundCache.get());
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

      sharedBackgroundCache = backgroundCache;
    }
  }

}

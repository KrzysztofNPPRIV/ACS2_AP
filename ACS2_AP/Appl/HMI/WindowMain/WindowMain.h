#ifndef WINDOWMAIN_H
#define WINDOWMAIN_H

#include "Appl/Parameters/ParametersAudio/ParametersAudio.h"
#include "Appl/ApplUtils/Timer/Timer.h"

#include <QWidget>
#include <QDir>
#include <QMap>
#include <QPair>
#include <QPainter>
#include <QPixmap>
#include <memory>

namespace HMI
{
  class WindowMain : public QWidget
  {
      Q_OBJECT
      Q_DISABLE_COPY(WindowMain)

    public:
      enum class WindowType { Window_1920x1200 };

      explicit WindowMain(QWidget *parent,
                          const QString &bmpFolderPath,
                          const WindowType windowType);
      virtual ~WindowMain() = default;

      void showWindow();
      void hideWindow();

    protected:
      enum class State { Inactive, Active };

      static constexpr qint32 hideWindowDelay = 500;

      void paintEvent(QPaintEvent *event) override;
      void mousePressEvent(QMouseEvent * event) override;
      void mouseReleaseEvent(QMouseEvent * event) override;
      void mouseMoveEvent(QMouseEvent * event) override;
      void wheelEvent(QWheelEvent *event) override;
      virtual void paintContent(QPainter &p, const QRect &dirtyRect);
      virtual void showContent();
      virtual void hideContent();
      virtual void pressContent(QMouseEvent *event);
      virtual void releaseContent(QMouseEvent *event);
      virtual void moveContent(QMouseEvent *event);
      virtual void wheelContent(QWheelEvent *event);
      qint8 volumeGet() const;
      qint8 volumeGet(Parameters::ParametersAudio::OutputType output) const;
      bool muteGet() const;
      Parameters::ParametersAudio::OutputType outputGet() const;

      QPair<qint32, qint32> windowSizeGet() const;
      QPair<qint32, qint32> windowPosGet() const;
      void drawBackground(QPainter &p, const QRect &dirtyRect);
      void drawChassisPanel(QPainter &p, const QRectF &r, double radius, const QColor &borderColor = QColor(255, 255, 255, 22));
      void drawTactileButton(QPainter &p, const QRectF &r, double radius, bool highlighted = false, const QColor &accentBorder = QColor(56, 189, 248, 180));

      const QDir bmpFolder;
      const WindowType windowType;
      static QMap<Parameters::ParametersAudio::OutputType, qint8> volume;
      static bool mute;
      static Parameters::ParametersAudio::OutputType output;
      static Parameters::ParametersAudio::InputType input;
      State state;

    private:
      void initBackgroundCache();

      std::shared_ptr<QPixmap> backgroundCache;
      static std::weak_ptr<QPixmap> sharedBackgroundCache;
      static const QMap<WindowType, QPair<qint32, qint32>> windowSize;
      static const QMap<WindowType, QPair<qint32, qint32>> windowPos;
      ApplUtils::Timer *hideWindowTimer;
  };
}
#endif // WINDOWMAIN_H

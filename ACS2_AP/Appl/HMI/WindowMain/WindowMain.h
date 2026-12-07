#ifndef WINDOWMAIN_H
#define WINDOWMAIN_H

#include <QWidget>
#include <QDir>
#include <QMap>
#include <QPair>
#include <QPainter>
#include <QPixmap>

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

      void showWindow();
      void hideWindow();

    protected:
      static constexpr qint32 hideWindowDelay = 500;

      void paintEvent(QPaintEvent *event) override;
      void mousePressEvent(QMouseEvent * event) override;
      void mouseReleaseEvent(QMouseEvent * event) override;
      void mouseMoveEvent(QMouseEvent * event) override;
      virtual void paintContent(QPainter &p, const QRect &dirtyRect);
      virtual void showContent();
      virtual void hideContent();

      QPair<qint32, qint32> windowSizeGet() const;
      QPair<qint32, qint32> windowPosGet() const;
      void drawBackground(QPainter &p);
      void drawChassisPanel(QPainter &p, const QRectF &r, double radius, const QColor &borderColor = QColor(255, 255, 255, 22));
      void drawTactileButton(QPainter &p, const QRectF &r, double radius, bool highlighted = false, const QColor &accentBorder = QColor(56, 189, 248, 180));

      const QDir bmpFolder;
      const WindowType windowType;

    private:
      enum class State { Inactive, Active };

      void initBackgroundCache();

      State state;
      QPixmap backgroundCache;
      static const QMap<WindowType, QPair<qint32, qint32>> windowSize;
      static const QMap<WindowType, QPair<qint32, qint32>> windowPos;
  };
}
#endif // WINDOWMAIN_H

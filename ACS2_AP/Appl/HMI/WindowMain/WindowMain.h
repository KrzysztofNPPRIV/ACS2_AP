#ifndef WINDOWMAIN_H
#define WINDOWMAIN_H

#include <QMainWindow>

namespace Ui {
class WindowMain;
}

namespace HMI
{
  class WindowMain : public QMainWindow
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(WindowMain)

    public:
      explicit WindowMain(QWidget *parent,
                          QString bmpFolderPath,
                          qint32 sizeX,
                          qint32 sizeY,
                          qint32 posX,
                          qint32 posY) noexcept;
      virtual ~WindowMain() noexcept;

      virtual void paintEvent(QPaintEvent *event) noexcept override;
      void mousePressEvent(QMouseEvent * event) noexcept override;
      void mouseReleaseEvent(QMouseEvent * event) noexcept override;
      void mouseMoveEvent(QMouseEvent * event) noexcept override;
      virtual void showWindow() noexcept;
      virtual void hideWindow() noexcept;
      void resizeWindow(qint32 sizeX, qint32 sizeY) noexcept;

    protected:
      static constexpr qint32 hideWindowDelay = 500;
      const QString bmpFolderPath;

    private:
      enum class State { Inactive, Active };

      Ui::WindowMain *ui;
      State state;
      qint32 sizeX;
      qint32 sizeY;
      qint32 posX;
      qint32 posY;
  };
}
#endif // WINDOWMAIN_H

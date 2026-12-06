#ifndef WINDOWMAIN_H
#define WINDOWMAIN_H

#include <QMainWindow>
#include <QDir>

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
                          const QString &bmpFolderPath,
                          qint32 sizeX,
                          qint32 sizeY,
                          qint32 posX,
                          qint32 posY);
      ~WindowMain() override;

      void paintEvent(QPaintEvent *event) override;
      void mousePressEvent(QMouseEvent * event) override;
      void mouseReleaseEvent(QMouseEvent * event) override;
      void mouseMoveEvent(QMouseEvent * event) override;
      virtual void showWindow();
      virtual void hideWindow();
      void resizeWindow(qint32 sizeX, qint32 sizeY);

    protected:
      static constexpr qint32 hideWindowDelay = 500;

      const QDir bmpFolder;

    private:
      enum class State { Inactive, Active };

      Ui::WindowMain *ui;
      State state;
  };
}
#endif // WINDOWMAIN_H

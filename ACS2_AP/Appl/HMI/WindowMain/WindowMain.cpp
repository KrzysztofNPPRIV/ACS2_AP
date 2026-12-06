#include "WindowMain.h"
#include "ui_WindowMain.h"
#include "Appl/ApplUtils/Timer/Timer.h"

namespace HMI
{

  WindowMain::WindowMain(QWidget *parent,
                         const QString &bmpFolderPath,
                         qint32 sizeX,
                         qint32 sizeY,
                         qint32 posX,
                         qint32 posY)
    : QMainWindow(parent),
      bmpFolder{bmpFolderPath},
      ui(new Ui::WindowMain),
      state{WindowMain::State::Inactive}
  {
    ui->setupUi(this);

    setWindowFlags(Qt::FramelessWindowHint);
    resizeWindow(sizeX, sizeY);
    move(posX, posY);

    setAutoFillBackground(true);

    QPalette palette = this->palette();
    palette.setColor(QPalette::Window, Qt::white);
    setPalette(palette);
  }

  WindowMain::~WindowMain()
  {
    delete ui;
  }

  void WindowMain::paintEvent(QPaintEvent *event)
  {
    Q_UNUSED(event)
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

  void WindowMain::showWindow()
  {
    if (state != WindowMain::State::Active)
    {
      state = WindowMain::State::Active;
      show();
    }
  }

  void WindowMain::hideWindow()
  {
    if (state != WindowMain::State::Inactive)
    {
      state = WindowMain::State::Inactive;

      ApplUtils::timerSingleShot(hideWindowDelay, this, [this]()
      {
        if (state == WindowMain::State::Inactive)
        {
          hide();
        }
      });
    }
  }

  void WindowMain::resizeWindow(qint32 sizeX, qint32 sizeY)
  {
    setFixedSize(sizeX, sizeY);
  }

}

#include "WindowMain.h"
#include "ui_WindowMain.h"

#include <QTimer>

namespace HMI
{

  WindowMain::WindowMain(QWidget *parent,
                         QString bmpFolderPath,
                         qint32 sizeX,
                         qint32 sizeY,
                         qint32 posX,
                         qint32 posY) noexcept
    : QMainWindow(parent),
      bmpFolderPath{bmpFolderPath + "/"},
      ui(new Ui::WindowMain),
      sizeX{sizeX},
      sizeY{sizeY},
      posX{posX},
      posY{posY}
  {
    ui->setupUi(this);

    setWindowFlags(Qt::FramelessWindowHint);
    resizeWindow(sizeX, sizeY);

    setAutoFillBackground(true);

    QPalette palette = this->palette();
    palette.setColor(QPalette::Window, 0xFFFFFF);
    setPalette(palette);

    state = WindowMain::State::Inactive;
  }

  HMI::WindowMain::~WindowMain() noexcept
  {
    delete ui;
  }

  void HMI::WindowMain::paintEvent(QPaintEvent *event) noexcept
  {

  }

  void HMI::WindowMain::mousePressEvent(QMouseEvent *event) noexcept
  {

  }

  void HMI::WindowMain::mouseReleaseEvent(QMouseEvent *event) noexcept
  {

  }

  void HMI::WindowMain::mouseMoveEvent(QMouseEvent *event) noexcept
  {

  }

  void HMI::WindowMain::showWindow() noexcept
  {
    if (state != WindowMain::State::Active)
    {
      state = WindowMain::State::Active;
      show();
    }
  }

  void HMI::WindowMain::hideWindow() noexcept
  {
    if (state != WindowMain::State::Inactive)
    {
      state = WindowMain::State::Inactive;

      QTimer::singleShot(hideWindowDelay, [this]()
      {
        hide();
      });
    }
  }

  void HMI::WindowMain::resizeWindow(qint32 sizeX, qint32 sizeY) noexcept
  {
    this->sizeX = sizeX;
    this->sizeY = sizeY;

    setMaximumSize(sizeX, sizeY);
    setMinimumSize(sizeX, sizeY);
    setGeometry(posX, posY, sizeX, sizeY);
  }

}

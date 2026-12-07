#ifndef WINDOWHOME_H
#define WINDOWHOME_H

#include "Appl/HMI/WindowMain/WindowMain.h"
#include "Appl/ApplUtils/Timer/Timer.h"

namespace HMI
{
  class WindowHome : public WindowMain
  {
      Q_OBJECT
      Q_DISABLE_COPY(WindowHome)

    public:
      explicit WindowHome(QWidget *parent, const QString &bmpFolderPath, const WindowType windowType);

    protected:
      void paintContent(QPainter &p, const QRect &dirtyRect) override;
      void showContent() override;
      void hideContent() override;

    private:
      static constexpr qint32 clockBoxRefreshPeriod = 50;

      void drawTopHeader(QPainter &p);
      void clockBoxRefresh();

      static const QRectF topHeaderRect;
      static const QRectF audioSettingsBtnRect;
      static const QRectF settingsBtnRect;
      static const QRectF standbyBtnRect;
      static const QRectF clockBox;

      qint32 clockBoxSecond;
      ApplUtils::Timer *clockBoxRefreshTimer;
  };
}
#endif // WINDOWHOME_H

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
      ~WindowHome() override = default;

      void volumeSet(qint8 speakers, qint8 headphones, bool mute);
      void outputSet(Parameters::ParametersAudio::OutputType output);

    protected:
      void paintContent(QPainter &p, const QRect &dirtyRect) override;
      void showContent() override;
      void hideContent() override;

    private:
      static constexpr qint32 clockBoxRefreshPeriod = 50;

      void drawTopHeader(QPainter &p);
      void drawMasterVolumePanel(QPainter &p);
      QString formatDb(int val) const;
      void clockBoxRefresh();

      static const QRectF topHeaderRect;
      static const QRectF audioSettingsBtnRect;
      static const QRectF settingsBtnRect;
      static const QRectF standbyBtnRect;
      static const QRectF clockBox;
      static const QRectF masterVolumePanelRect;
      static const QRectF volDownBtnRect;
      static const QRectF muteBtnRect;
      static const QRectF volUpBtnRect;

      qint32 clockBoxMinute;
      ApplUtils::Timer *clockBoxRefreshTimer;
  };
}
#endif // WINDOWHOME_H

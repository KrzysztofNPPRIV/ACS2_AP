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
      void inputSet(Parameters::ParametersAudio::InputType input);

    protected:
      void paintContent(QPainter &p, const QRect &dirtyRect) override;
      void showContent() override;
      void hideContent() override;
      void pressContent(QMouseEvent *event) override;
      void moveContent(QMouseEvent *event) override;
      void wheelContent(QWheelEvent *event) override;
      void releaseContent(QMouseEvent *event) override;

    private:
      static constexpr qint32 clockBoxRefreshPeriod = 50;
      static constexpr qint32 volumeRepeatTime = 25;
      static constexpr qint32 volumeOnHoldDelayTime = 500 - volumeRepeatTime;

      void drawTopHeader(QPainter &p);
      void drawMasterVolumePanel(QPainter &p);
      void drawAudioOutputPanel(QPainter &p);
      void drawOutputCard(QPainter &p, const QRectF &r, const QString &title, bool active, qint32 memDb);
      void drawInputSourcePanel(QPainter &p);
      void drawInputPictogram(QPainter &p, const QString &name, const QPointF &c, const QColor &col);
      QRectF inputCardRect(qint32 idx) const;
      QString formatDb(qint32 val) const;
      void clockBoxRefresh();
      void changeVolumeBy(qint32 delta);
      void updateVolumeFromPoint(const QPointF &pt);

      static const QRectF topHeaderRect;
      static const QRectF audioSettingsBtnRect;
      static const QRectF settingsBtnRect;
      static const QRectF standbyBtnRect;
      static const QRectF clockBox;
      static const QRectF masterVolumePanelRect;
      static const QRectF outputPanelRect;
      static const QRectF inputPanelRect;
      static const QRectF volDownBtnRect;
      static const QRectF muteBtnRect;
      static const QRectF volUpBtnRect;
      static const QRectF speakersCardRect;
      static const QRectF headphonesCardRect;
      static const QMap<Parameters::ParametersAudio::InputType, QString> inputName;

      qint32 clockBoxMinute;
      ApplUtils::Timer *clockBoxRefreshTimer;
      qint32 volumeHoldStepDir;
      ApplUtils::Timer *volumeOnHoldDelayTimer;
      ApplUtils::Timer *volumeRepeatTimer;
      bool volumeDraggingDial;

    private slots:
      void volumeOnHoldDelayExpired();
      void volumeRepeatExpired();

    signals:
      void signalVolumeChangeBy(qint32 next);
      void signalMuteChanged();
      void signalOutputChanged(Parameters::ParametersAudio::OutputType output);
      void signalInputChanged(Parameters::ParametersAudio::InputType input);
  };
}
#endif // WINDOWHOME_H

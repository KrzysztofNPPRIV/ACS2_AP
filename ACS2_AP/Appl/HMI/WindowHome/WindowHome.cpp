#include "WindowHome.h"

#include <QRectF>
#include <QLinearGradient>
#include <QDate>
#include <QDateTime>
#include <QTime>
#include <cmath>
#include <QMouseEvent>
#include <QPainterPath>

namespace HMI
{
  const QRectF WindowHome::topHeaderRect{44, 36, 1832, 92};
  const QRectF WindowHome::audioSettingsBtnRect{1264, 54, 232, 56};
  const QRectF WindowHome::settingsBtnRect{1510, 54, 166, 56};
  const QRectF WindowHome::standbyBtnRect{1690, 54, 158, 56};
  const QRectF WindowHome::clockBox{755, 54, 410, 56};
  const QRectF WindowHome::masterVolumePanelRect{44, 156, 1096, 1008};
  const QRectF WindowHome::outputPanelRect{1168, 914, 708, 250};
  const QRectF WindowHome::inputPanelRect{1168, 156, 708, 730};
  const QRectF WindowHome::volDownBtnRect{76, 1054, 332, 78};
  const QRectF WindowHome::muteBtnRect{426, 1054, 332, 78};
  const QRectF WindowHome::volUpBtnRect{776, 1054, 332, 78};
  const QRectF WindowHome::speakersCardRect{1196, 986, 318, 150};
  const QRectF WindowHome::headphonesCardRect{1530, 986, 318, 150};

  const QMap<Parameters::ParametersAudio::InputType, QString> WindowHome::inputName =
  {
    { Parameters::ParametersAudio::InputType::TV,         "TV" },
    { Parameters::ParametersAudio::InputType::Spotify,    "Spotify" },
    { Parameters::ParametersAudio::InputType::CD,         "CD" },
    { Parameters::ParametersAudio::InputType::Bluetooth,  "Bluetooth" },
    { Parameters::ParametersAudio::InputType::PC,         "PC" }
  };

  WindowHome::WindowHome(QWidget *parent, const QString &bmpFolderPath, const WindowType windowType)
    : WindowMain{parent, bmpFolderPath, windowType },
      clockBoxMinute{-1},
      clockBoxRefreshTimer{nullptr},
      volumeHoldStepDir(0),
      volumeDraggingDial{false}
  {
    clockBoxRefreshTimer = ApplUtils::timerCyclic(this, [this]() { this->clockBoxRefresh(); });
    volumeOnHoldDelayTimer = ApplUtils::timerCyclic(this, [this] () { this->volumeOnHoldDelayExpired(); });
    volumeRepeatTimer = ApplUtils::timerCyclic(this, [this] () { this->volumeRepeatExpired(); });
  }

  void WindowHome::volumeSet(qint8 speakers, qint8 headphones, bool mute)
  {
    volume.insert(Parameters::ParametersAudio::OutputType::Speakers, speakers);
    volume.insert(Parameters::ParametersAudio::OutputType::Headphones, headphones);
    WindowMain::mute = mute;

    if (state == WindowMain::State::Active)
    {
      QRegion dirtyRegion(masterVolumePanelRect.toAlignedRect());
      dirtyRegion = dirtyRegion.united(outputPanelRect.toAlignedRect());
      update(dirtyRegion);
    }
  }

  void WindowHome::outputSet(Parameters::ParametersAudio::OutputType output)
  {
    WindowMain::output = output;

    if (state == WindowMain::State::Active)
    {
      QRegion dirtyRegion(masterVolumePanelRect.toAlignedRect());
      dirtyRegion = dirtyRegion.united(outputPanelRect.toAlignedRect());
      update(dirtyRegion);
    }
  }

  void WindowHome::inputSet(Parameters::ParametersAudio::InputType input)
  {
    WindowMain::input = input;

    if (state == WindowMain::State::Active)
    {
      update(inputPanelRect.toAlignedRect());
    }
  }

  void WindowHome::paintContent(QPainter &p, const QRect &dirtyRect)
  {
    if (dirtyRect.intersects(topHeaderRect.toAlignedRect()))
    {
      drawTopHeader(p);
    }

    if (dirtyRect.intersects(masterVolumePanelRect.toAlignedRect()))
    {
      drawMasterVolumePanel(p);
    }

    if (dirtyRect.intersects(outputPanelRect.toAlignedRect()))
    {
      drawAudioOutputPanel(p);
    }

    if (dirtyRect.intersects(inputPanelRect.toAlignedRect()))
    {
      drawInputSourcePanel(p);
    }
  }

  void WindowHome::showContent()
  {
    clockBoxMinute = -1;
    clockBoxRefresh();
    if (clockBoxRefreshTimer != nullptr)
    {
      clockBoxRefreshTimer->start(clockBoxRefreshPeriod);
    }
  }

  void WindowHome::hideContent()
  {
    if (clockBoxRefreshTimer != nullptr)
    {
      clockBoxRefreshTimer->stop();
    }

    if (volumeOnHoldDelayTimer != nullptr)
    {
      volumeOnHoldDelayTimer->stop();
    }

    if (volumeRepeatTimer != nullptr)
    {
      volumeRepeatTimer->stop();
    }

    volumeHoldStepDir = 0;
    volumeDraggingDial = false;
  }

  void WindowHome::pressContent(QMouseEvent *event)
  {
    QPointF pt = QPointF(event->pos());

    QPointF dialCenter(592.0, 624.0);
    double dist = std::hypot(pt.x() - dialCenter.x(), pt.y() - dialCenter.y());
    if (dist <= 275.0)
    {
      volumeDraggingDial = true;
      updateVolumeFromPoint(pt);
    }
    else if (volDownBtnRect.contains(pt))
    {
      changeVolumeBy(-1);
      volumeHoldStepDir = -1;

      if (volumeOnHoldDelayTimer != nullptr)
      {
        volumeOnHoldDelayTimer->start(volumeOnHoldDelayTime);
      }
    }
    else if (volUpBtnRect.contains(pt))
    {
      changeVolumeBy(1);
      volumeHoldStepDir = 1;

      if (volumeOnHoldDelayTimer != nullptr)
      {
        volumeOnHoldDelayTimer->start(volumeOnHoldDelayTime);
      }
    }
    else if (muteBtnRect.contains(pt))
    {
      emit signalMuteChanged();
    }
    else if (speakersCardRect.contains(pt))
    {
      emit signalOutputChanged(Parameters::ParametersAudio::OutputType::Speakers);
    }
    else if (headphonesCardRect.contains(pt))
    {
      emit signalOutputChanged(Parameters::ParametersAudio::OutputType::Headphones);
    }
    else
    {
      // Input Source cards
      for (qint32 i = 0; i < static_cast<qint32>(Parameters::ParametersAudio::InputType::End); ++i)
      {
        if (inputCardRect(i).contains(pt))
        {
          if (input != static_cast<Parameters::ParametersAudio::InputType>(i))
          {
            emit signalInputChanged(static_cast<Parameters::ParametersAudio::InputType>(i));
          }
          return;
        }
      }
    }
  }

  void WindowHome::moveContent(QMouseEvent *event)
  {
    QPointF pt = QPointF{event->pos()};

    if (volumeDraggingDial)
    {
      updateVolumeFromPoint(pt);
    }
  }

  void WindowHome::wheelContent(QWheelEvent *event)
  {
    if (state == WindowMain::State::Active)
    {
#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
      qint32 delta = event->angleDelta().y();
#else
      qint32 delta = event->delta();
#endif

      if (delta != 0)
      {
        changeVolumeBy(delta > 0 ? 1 : -1);
      }
    }
  }

  void WindowHome::releaseContent(QMouseEvent *event)
  {
    Q_UNUSED(event)

    volumeDraggingDial = false;

    if (volumeOnHoldDelayTimer != nullptr)
    {
      volumeOnHoldDelayTimer->stop();
    }

    if (volumeRepeatTimer != nullptr)
    {
      volumeRepeatTimer->stop();
    }

    if (volumeHoldStepDir != 0)
    {
      volumeHoldStepDir = 0;
      update(masterVolumePanelRect.toAlignedRect());
    }
  }

  void WindowHome::drawTopHeader(QPainter &p)
  {
    drawChassisPanel(p, topHeaderRect, 16);

    // Brand emblem on the left
    QRectF badgeBox(72, 58, 48, 48);
    QLinearGradient badgeGrad(badgeBox.topLeft(), badgeBox.bottomRight());
    badgeGrad.setColorAt(0.0, QColor(0x1E293B));
    badgeGrad.setColorAt(1.0, QColor(0x020617));
    p.setPen(QPen(QColor(255, 255, 255, 38), 1.2));
    p.setBrush(badgeGrad);
    p.drawRoundedRect(badgeBox, 12, 12);

    // Clock/dial icon + red-amber dot in the center
    p.setPen(QPen(QColor(0x38BDF8), 2.0, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QPointF(96, 82), 11, 11);
    p.drawLine(QPointF(96, 76), QPointF(96, 82));
    p.drawLine(QPointF(96, 82), QPointF(100, 86));
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0xF59E0B));
    p.drawEllipse(QPointF(96, 82), 2.5, 2.5);

    // The inscription TECMOR + ACS-2 + AUDIO COMPONENT SYSTEM
    QFont brandFont("Sans", 15, QFont::Bold);
    brandFont.setLetterSpacing(QFont::AbsoluteSpacing, 3.2);
    p.setFont(brandFont);
    p.setPen(QColor(0xF1F5F9));
    p.drawText(QRectF(136, 56, 160, 26), Qt::AlignLeft | Qt::AlignVCenter, "TECMOR");

    QRectF acsPill(286, 57, 74, 24);
    p.setPen(QPen(QColor(56, 189, 248, 85), 1.0));
    p.setBrush(QColor(14, 165, 233, 38));
    p.drawRoundedRect(acsPill, 5, 5);
    QFont pillFont("Monospace", 9, QFont::Bold);
    p.setFont(pillFont);
    p.setPen(QColor(0x38BDF8));
    p.drawText(acsPill, Qt::AlignCenter, "ACS-2");

    QFont subFont("Sans", 9, QFont::Normal);
    subFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.2);
    p.setFont(subFont);
    p.setPen(QColor(0x94A3B8));
    p.drawText(QRectF(136, 85, 360, 20), Qt::AlignLeft | Qt::AlignVCenter, "AUDIO COMPONENT SYSTEM");

    // Center panel with date and time
    p.setPen(QPen(QColor(255, 255, 255, 26), 1.0));
    p.setBrush(QColor(0, 0, 0, 128));
    p.drawRoundedRect(clockBox, 12, 12);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0x38BDF8));
    p.drawEllipse(QPointF(786, 82), 5, 5);

    QDateTime now = QDateTime::currentDateTime();
    static const char *daysEn[] = {"MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
    static const char *monthsEn[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    QString dateStr = QString("%1, %2 %3 %4")
                          .arg(daysEn[now.date().dayOfWeek() - 1])
                          .arg(now.date().day(), 2, 10, QChar('0'))
                          .arg(monthsEn[now.date().month() - 1])
                          .arg(now.date().year());
    QString timeStr = now.toString("HH:mm");

    QFont dateFont("Monospace", 12, QFont::Bold);
    p.setFont(dateFont);
    p.setPen(QColor(0xE2E8F0));
    p.drawText(QRectF(802, 54, 225, 56), Qt::AlignLeft | Qt::AlignVCenter, dateStr);

    p.setPen(QPen(QColor(255, 255, 255, 40), 1.0));
    p.drawLine(QPointF(1038, 68), QPointF(1038, 96));

    QFont timeFont("Monospace", 19, QFont::Bold);
    p.setFont(timeFont);
    p.setPen(QColor(0xF8FAFC));
    p.drawText(QRectF(1050, 54, 105, 56), Qt::AlignCenter, timeStr);

    // AUDIO SETTINGS button
    drawTactileButton(p, audioSettingsBtnRect, 12);
    p.setPen(QPen(QColor(0xF59E0B), 2.0, Qt::SolidLine, Qt::RoundCap));
    int sx = int(audioSettingsBtnRect.left()) + 22;
    int sy = int(audioSettingsBtnRect.center().y());
    p.drawLine(sx, sy - 8, sx, sy + 8);
    p.drawLine(sx + 6, sy - 8, sx + 6, sy + 8);
    p.drawLine(sx + 12, sy - 8, sx + 12, sy + 8);
    p.drawLine(sx - 2, sy - 2, sx + 2, sy - 2);
    p.drawLine(sx + 4, sy + 3, sx + 8, sy + 3);
    p.drawLine(sx + 10, sy - 4, sx + 14, sy - 4);

    QFont btnFont("Sans", 10, QFont::Bold);
    btnFont.setLetterSpacing(QFont::AbsoluteSpacing, 1.5);
    p.setFont(btnFont);
    p.setPen(QColor(0xE2E8F0));
    p.drawText(QRectF(audioSettingsBtnRect.left() + 44,
                      audioSettingsBtnRect.top(),
                      audioSettingsBtnRect.width() - 52,
                      audioSettingsBtnRect.height()),
                      Qt::AlignLeft | Qt::AlignVCenter,
                      "AUDIO SETTINGS");

    // SETTINGS button
    drawTactileButton(p, settingsBtnRect, 12);
    p.setPen(QPen(QColor(0x38BDF8), 2.0));
    p.setBrush(Qt::NoBrush);
    QPointF gc(settingsBtnRect.left() + 28, settingsBtnRect.center().y());
    p.drawEllipse(gc, 6.5, 6.5);
    for (int a = 0; a < 360; a += 45)
    {
      double rad = a * M_PI / 180.0;
      p.drawLine(QPointF(gc.x() + 7.5 * std::cos(rad), gc.y() + 7.5 * std::sin(rad)),
                 QPointF(gc.x() + 10.0 * std::cos(rad), gc.y() + 10.0 * std::sin(rad)));
    }
    p.setPen(QColor(0xE2E8F0));
    p.drawText(QRectF(settingsBtnRect.left() + 46,
                      settingsBtnRect.top(),
                      settingsBtnRect.width() - 52,
                      settingsBtnRect.height()),
                      Qt::AlignLeft | Qt::AlignVCenter,
                      "SETTINGS");

    // STANDBY button
    drawTactileButton(p, standbyBtnRect, 12);
    p.setPen(QPen(QColor(0xF87171), 2.2, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    QPointF sc(standbyBtnRect.left() + 28, standbyBtnRect.center().y());
    p.drawArc(QRectF(sc.x() - 8, sc.y() - 8, 16, 16), 130 * 16, 280 * 16);
    p.drawLine(QPointF(sc.x(), sc.y() - 10), QPointF(sc.x(), sc.y() - 1));
    p.setPen(QColor(0xE2E8F0));
    p.drawText(QRectF(standbyBtnRect.left() + 46,
                      standbyBtnRect.top(),
                      standbyBtnRect.width() - 52,
                      standbyBtnRect.height()),
                      Qt::AlignLeft | Qt::AlignVCenter,
                      "STANDBY");
  }

  void WindowHome::drawMasterVolumePanel(QPainter &p)
  {
    drawChassisPanel(p, masterVolumePanelRect, 24);

    // MASTER VOLUME section header
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0x38BDF8));
    p.drawRoundedRect(QRectF(76, 192, 8, 20), 4, 4);

    QFont secFont("Sans", 13, QFont::Bold);
    secFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.5);
    p.setFont(secFont);
    p.setPen(QColor(0xF1F5F9));
    p.drawText(QRectF(96, 186, 340, 32), Qt::AlignLeft | Qt::AlignVCenter, "MASTER VOLUME");

    // Gain stage badge (NOMINAL GAIN / HIGH BOOST / OUTPUT MUTED)
    qint32 vol = volumeGet();
    QString badgeText = "NOMINAL GAIN";
    QColor badgeBg(15, 23, 42, 230);
    QColor badgeBorder(56, 189, 248, 70);
    QColor badgeFg(0x38BDF8);

    if (muteGet())
    {
      badgeText = "OUTPUT MUTED";
      badgeBg = QColor(76, 5, 25, 190);
      badgeBorder = QColor(244, 63, 94, 110);
      badgeFg = QColor(0xFDA4AF);
    }
    else if (vol > 0)
    {
      badgeText = "HIGH BOOST (+GAIN)";
      badgeBg = QColor(69, 26, 3, 190);
      badgeBorder = QColor(245, 158, 11, 110);
      badgeFg = QColor(0xFCD34D);
    }
    else if (vol <= -60)
    {
      badgeText = "LOW LEVEL ATTENUATION";
      badgeBorder = QColor(255, 255, 255, 40);
      badgeFg = QColor(0x94A3B8);
    }

    QRectF badgeRect(840, 184, 268, 36);
    p.setPen(QPen(badgeBorder, 1.0));
    p.setBrush(badgeBg);
    p.drawRoundedRect(badgeRect, 8, 8);
    QFont badgeFont("Monospace", 10, QFont::Bold);
    p.setFont(badgeFont);
    p.setPen(badgeFg);
    p.drawText(badgeRect, Qt::AlignCenter, badgeText);

    // ==================== ROTARY VOLUME DIAL (592, 624) ====================
    QPointF c(592.0, 624.0);
    const double R = 232.0;

    // Outer halo ring
    p.setPen(QPen(QColor(255, 255, 255, 12), 1.5));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(c, 258, 258);

    const double minDb = static_cast<double>(Parameters::ParametersAudio::volumeMin);
    const double maxDb = static_cast<double>(Parameters::ParametersAudio::volumeMax);
    const double spanDb = maxDb - minDb;

    // 1 dB step tick marks (-80 .. +15)
    for (qint32 db = Parameters::ParametersAudio::volumeMin; db <= Parameters::ParametersAudio::volumeMax; ++db)
    {
      double ratio = (static_cast<double>(db) - minDb) / spanDb;
      double deg = 135.0 + ratio * 270.0;
      double rad = deg * M_PI / 180.0;
      bool major = (db % 5 == 0);
      double rIn = major ? 245.0 : 249.0;
      double rOut = 256.0;

      QColor tickColor = (db > 0) ? QColor(245, 158, 11, 145)
                                  : (major ? QColor(248, 250, 252, 95) : QColor(248, 250, 252, 38));
      p.setPen(QPen(tickColor, major ? 2.0 : 1.0));
      p.drawLine(QPointF(c.x() + rIn * std::cos(rad), c.y() + rIn * std::sin(rad)),
                 QPointF(c.x() + rOut * std::cos(rad), c.y() + rOut * std::sin(rad)));
    }

    // Background track arc (270 deg: QPainter start = 225 deg, sweep = -270 deg)
    QRectF arcRect(c.x() - R, c.y() - R, R * 2.0, R * 2.0);
    p.setPen(QPen(QColor(255, 255, 255, 20), 14.0, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(arcRect, 225 * 16, -270 * 16);

    // True angular QConicalGradient (yellow from -30 dB to -10 dB)
    if (vol > Parameters::ParametersAudio::volumeMin)
    {
      auto dbToStop = [minDb, spanDb](double targetDb)
      {
        return qBound(0.25, 1.0 - 0.75 * ((targetDb - minDb) / spanDb), 1.0);
      };

      QConicalGradient conic(c, 225.0);
      // Qt QConicalGradient runs counter-clockwise (0..1)
      // Our arc runs clockwise (from 1.0 down to 0.25 across 270 deg)
      conic.setColorAt(1.000, QColor(0x0284C7));           // volumeMin
      conic.setColorAt(dbToStop(-37.0), QColor(0x38BDF8)); // -37 dB
      conic.setColorAt(dbToStop(-30.0), QColor(0xFACC15)); // -30 dB
      conic.setColorAt(dbToStop(-10.0), QColor(0xFACC15)); // -10 dB
      conic.setColorAt(dbToStop(-2.0),  QColor(0xEF4444)); // -2 dB
      conic.setColorAt(0.250, QColor(0xDC2626));           // volumeMax

      double sweepRatio = (static_cast<double>(vol) - minDb) / spanDb;
      qint32 spanAngle16 = -qint32(std::round(sweepRatio * 270.0 * 16.0));

      QPen activePen(QBrush(conic), 14.0, Qt::SolidLine, Qt::RoundCap);
      p.setOpacity(muteGet() ? 0.25 : 1.0);
      p.setPen(activePen);
      p.drawArc(arcRect, 225 * 16, spanAngle16);
      p.setOpacity(1.0);
    }

    // 0 dB Unity Gain reference marker
    double zeroDeg = 135.0 + ((0.0 - minDb) / spanDb) * 270.0;
    double zeroRad = zeroDeg * M_PI / 180.0;
    p.setPen(QPen(QColor(0xF59E0B), 2.5, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(c.x() + 217.0 * std::cos(zeroRad), c.y() + 217.0 * std::sin(zeroRad)),
               QPointF(c.x() + 246.0 * std::cos(zeroRad), c.y() + 246.0 * std::sin(zeroRad)));

    // Inner machined aluminum knob
    QLinearGradient bezel(c.x(), c.y() - 192, c.x(), c.y() + 192);
    bezel.setColorAt(0.0, QColor(255, 255, 255, 42));
    bezel.setColorAt(1.0, QColor(255, 255, 255, 6));
    p.setPen(Qt::NoPen);
    p.setBrush(bezel);
    p.drawEllipse(c, 192, 192);

    QRadialGradient knobBody(c.x() - 35, c.y() - 45, 240);
    knobBody.setColorAt(0.0, QColor(0x222836));
    knobBody.setColorAt(0.65, QColor(0x10131A));
    knobBody.setColorAt(1.0, QColor(0x090B0F));
    p.setPen(QPen(QColor(255, 255, 255, 24), 1.5));
    p.setBrush(knobBody);
    p.drawEllipse(c, 186, 186);

    p.setPen(QPen(QColor(0, 0, 0, 170), 2.0));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(c, 168, 168);

    // Rotary position indicator dot on arc
    double curDeg = 135.0 + ((static_cast<double>(vol) - minDb) / spanDb) * 270.0;
    double curRad = curDeg * M_PI / 180.0;
    QPointF thumb(c.x() + R * std::cos(curRad), c.y() + R * std::sin(curRad));
    QColor thumbStroke = (vol > -10) ? (vol >= -2 ? QColor(0xEF4444) : QColor(0xF97316))
                                     : (vol >= -30 ? QColor(0xFACC15) : QColor(0x38BDF8));
    p.setPen(QPen(thumbStroke, 3.0));
    p.setBrush(QColor(0xF8FAFC));
    p.drawEllipse(thumb, 9, 9);

    // Active output pill inside knob center
    QRectF pill(c.x() - 95, c.y() - 102, 190, 28);
    p.setPen(QPen(QColor(255, 255, 255, 28), 1.0));
    p.setBrush(QColor(0, 0, 0, 140));
    p.drawRoundedRect(pill, 14, 14);

    bool isSpk = (outputGet() == Parameters::ParametersAudio::OutputType::Speakers);
    p.setPen(Qt::NoPen);
    p.setBrush(isSpk ? QColor(0xFBBF24) : QColor(0x38BDF8));
    p.drawEllipse(QPointF(pill.left() + 18, pill.center().y()), 4, 4);

    QFont pillOutFont("Monospace", 9, QFont::Bold);
    pillOutFont.setLetterSpacing(QFont::AbsoluteSpacing, 1.8);
    p.setFont(pillOutFont);
    p.setPen(isSpk ? QColor(0xFCD34D) : QColor(0x7DD3FC));
    p.drawText(QRectF(pill.left() + 26, pill.top(), pill.width() - 32, pill.height()),
               Qt::AlignCenter, isSpk ? "SPEAKERS OUT" : "HEADPHONES OUT");

    // Digital volume readout in dB
    if (muteGet())
    {
      QFont muteValFont("Monospace", 48, QFont::Bold);
      p.setFont(muteValFont);
      p.setPen(QColor(0xFB7185));
      p.drawText(QRectF(c.x() - 170, c.y() - 56, 340, 110), Qt::AlignCenter, "MUTED");
    }
    else
    {
      QFont dbFont("Monospace", 68, QFont::Bold);
      p.setFont(dbFont);
      p.setPen(vol > 0 ? QColor(0xFCD34D) : QColor(0xF8FAFC));
      p.drawText(QRectF(c.x() - 165, c.y() - 62, 255, 118), Qt::AlignRight | Qt::AlignVCenter, formatDb(vol));

      QFont unitFont("Monospace", 22, QFont::Bold);
      p.setFont(unitFont);
      p.setPen(QColor(0x94A3B8));
      p.drawText(QRectF(c.x() + 98, c.y() - 30, 70, 76), Qt::AlignLeft | Qt::AlignVCenter, "dB");
    }

    // Scale range labels: -80 / 0 dB / +15
    QFont scaleFont("Monospace", 10, QFont::Bold);
    p.setFont(scaleFont);
    p.setPen(QColor(0x64748B));
    p.drawText(QRectF(c.x() - 120, c.y() + 82, 60, 24), Qt::AlignLeft | Qt::AlignVCenter, formatDb(Parameters::ParametersAudio::volumeMin));
    p.setPen(QColor(0x94A3B8));
    p.drawText(QRectF(c.x() - 35, c.y() + 82, 70, 24), Qt::AlignCenter, "0 dB");
    p.setPen(QColor(245, 158, 11, 225));
    p.drawText(QRectF(c.x() + 60, c.y() + 82, 60, 24), Qt::AlignRight | Qt::AlignVCenter, formatDb(Parameters::ParametersAudio::volumeMax));

    // Bottom buttons: -1 dB, MUTE, +1 dB

    const bool downPressed = (volumeHoldStepDir == -1);
    QRectF rDown = downPressed ? volDownBtnRect.translated(0.0, 1.0) : volDownBtnRect;
    drawTactileButton(p, rDown, 16, downPressed, QColor(56, 189, 248, 180));
    if (downPressed)
    {
      p.setPen(Qt::NoPen);
      p.setBrush(QColor(56, 189, 248, 28));
      p.drawRoundedRect(rDown.adjusted(1, 1, -1, -1), 15, 15);
    }
    p.setPen(QPen(QColor(0x38BDF8), 2.5, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(rDown.center().x() - 62, rDown.center().y()),
               QPointF(rDown.center().x() - 46, rDown.center().y()));
    QFont stepFont("Monospace", 14, QFont::Bold);
    p.setFont(stepFont);
    p.setPen(QColor(0xF1F5F9));
    p.drawText(QRectF(rDown.center().x() - 34, rDown.top(), 110, rDown.height()), Qt::AlignLeft | Qt::AlignVCenter, "- 1 dB");

    QRectF rMute = muteBtnRect;
    drawTactileButton(p, rMute, 16, muteGet(), QColor(244, 63, 94, 190));
    if (muteGet())
    {
      p.setPen(Qt::NoPen);
      p.setBrush(QColor(76, 5, 25, 110));
      p.drawRoundedRect(rMute.adjusted(1, 1, -1, -1), 15, 15);
    }
    p.setPen(QColor(muteGet() ? 0xFDA4AF : 0xF1F5F9));
    p.drawText(rMute, Qt::AlignCenter, muteGet() ? "MUTED" : "MUTE");

    const bool upPressed = (volumeHoldStepDir == 1);
    QRectF rUp = upPressed ? volUpBtnRect.translated(0.0, 1.0) : volUpBtnRect;
    drawTactileButton(p, rUp, 16, upPressed, QColor(56, 189, 248, 180));
    if (upPressed)
    {
      p.setPen(Qt::NoPen);
      p.setBrush(QColor(56, 189, 248, 28));
      p.drawRoundedRect(rUp.adjusted(1, 1, -1, -1), 15, 15);
    }
    p.setPen(QPen(QColor(0x38BDF8), 2.5, Qt::SolidLine, Qt::RoundCap));
    double ux = rUp.center().x() - 54;
    double uy = rUp.center().y();
    p.drawLine(QPointF(ux - 8, uy), QPointF(ux + 8, uy));
    p.drawLine(QPointF(ux, uy - 8), QPointF(ux, uy + 8));
    p.setPen(QColor(0xF1F5F9));
    p.drawText(QRectF(rUp.center().x() - 34, rUp.top(), 110, rUp.height()), Qt::AlignLeft | Qt::AlignVCenter, "+ 1 dB");
  }

  void WindowHome::drawAudioOutputPanel(QPainter &p)
  {
    drawChassisPanel(p, outputPanelRect, 24);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0xFBBF24));
    p.drawRoundedRect(QRectF(1196, 944, 8, 20), 4, 4);

    QFont secFont("Sans", 13, QFont::Bold);
    secFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.4);
    p.setFont(secFont);
    p.setPen(QColor(0xF1F5F9));
    p.drawText(QRectF(1216, 938, 300, 32), Qt::AlignLeft | Qt::AlignVCenter, "AUDIO OUTPUT");

    drawOutputCard(p,
                   speakersCardRect,
                   "Speakers",
                   output == Parameters::ParametersAudio::OutputType::Speakers,
                   volumeGet(Parameters::ParametersAudio::OutputType::Speakers));
    drawOutputCard(p,
                   headphonesCardRect,
                   "Headphones",
                   output == Parameters::ParametersAudio::OutputType::Headphones,
                   volumeGet(Parameters::ParametersAudio::OutputType::Headphones));
  }

  void WindowHome::drawOutputCard(QPainter &p, const QRectF &r, const QString &title, bool active, qint32 memDb)
  {
    if (active)
    {
      QLinearGradient ag(r.topLeft(), r.bottomLeft());
      ag.setColorAt(0.0, QColor(245, 158, 11, 42));
      ag.setColorAt(1.0, QColor(22, 20, 18, 245));
      p.setPen(QPen(QColor(245, 158, 11, 215), 1.5));
      p.setBrush(ag);
    }
    else
    {
      QLinearGradient ig(r.topLeft(), r.bottomLeft());
      ig.setColorAt(0.0, QColor(26, 31, 41, 220));
      ig.setColorAt(1.0, QColor(16, 19, 26, 242));
      p.setPen(QPen(QColor(255, 255, 255, 18), 1.1));
      p.setBrush(ig);
    }
    p.drawRoundedRect(r, 16, 16);

    QRectF iconBox(r.left() + 20, r.top() + 20, 44, 44);
    p.setPen(QPen(QColor(255, 255, 255, 26), 1.0));
    p.setBrush(QColor(0, 0, 0, 115));
    p.drawRoundedRect(iconBox, 12, 12);

    QColor col = active ? QColor(0xFBBF24) : QColor(0xCBD5E1);
    p.setPen(QPen(col, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    QPointF ic = iconBox.center();
    if (title == "Speakers")
    {
      p.drawRoundedRect(QRectF(ic.x() - 7, ic.y() - 10, 14, 20), 2, 2);
      p.drawEllipse(QPointF(ic.x(), ic.y() + 3), 4, 4);
      p.drawPoint(QPointF(ic.x(), ic.y() - 5));
    }
    else
    {
      p.drawArc(QRectF(ic.x() - 9, ic.y() - 9, 18, 18), 0, 180 * 16);
      p.drawRoundedRect(QRectF(ic.x() - 10, ic.y(), 4, 8), 1.5, 1.5);
      p.drawRoundedRect(QRectF(ic.x() + 6, ic.y(), 4, 8), 1.5, 1.5);
    }

    // Output status LED
    p.setPen(Qt::NoPen);
    p.setBrush(active ? QColor(0xFBBF24) : QColor(0x334155));
    p.drawEllipse(QPointF(r.right() - 24, r.top() + 30), 6, 6);

    QFont outFont("Sans", 15, QFont::Bold);
    p.setFont(outFont);
    p.setPen(QColor(0xF1F5F9));
    p.drawText(QRectF(r.left() + 20, r.bottom() - 64, 200, 30), Qt::AlignLeft | Qt::AlignVCenter, title);

    QFont memFont("Monospace", 11, QFont::Bold);
    p.setFont(memFont);
    p.setPen(active ? QColor(0xFCD34D) : QColor(0x94A3B8));
    p.drawText(QRectF(r.right() - 120, r.bottom() - 36, 100, 24), Qt::AlignRight | Qt::AlignVCenter,
               QString("%1 dB").arg(formatDb(memDb)));
  }

  void WindowHome::drawInputSourcePanel(QPainter &p)
  {
    drawChassisPanel(p, inputPanelRect, 24);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0x38BDF8));
    p.drawRoundedRect(QRectF(1196, 188, 8, 20), 4, 4);

    QFont secFont("Sans", 13, QFont::Bold);
    secFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.4);
    p.setFont(secFont);
    p.setPen(QColor(0xF1F5F9));
    p.drawText(QRectF(1216, 182, 300, 32), Qt::AlignLeft | Qt::AlignVCenter, "INPUT SOURCE");

    QFont analogFont("Monospace", 10, QFont::Bold);
    p.setFont(analogFont);
    p.setPen(QColor(0x94A3B8));
    p.drawText(QRectF(1720, 182, 128, 32), Qt::AlignRight | Qt::AlignVCenter, "ANALOG");

    for (auto iter = inputName.begin(); iter != inputName.end(); ++iter)
    {
      bool active = (iter.key() == input);
      QRectF r = inputCardRect(static_cast<qint32>(iter.key()));

      if (active)
      {
        QLinearGradient ag(r.topLeft(), r.topRight());
        ag.setColorAt(0.0, QColor(56, 189, 248, 42));
        ag.setColorAt(0.55, QColor(20, 26, 36, 245));
        ag.setColorAt(1.0, QColor(16, 19, 26, 245));
        p.setPen(QPen(QColor(56, 189, 248, 215), 1.5));
        p.setBrush(ag);
      }
      else
      {
        QLinearGradient ig(r.topLeft(), r.bottomLeft());
        ig.setColorAt(0.0, QColor(26, 31, 41, 220));
        ig.setColorAt(1.0, QColor(16, 19, 26, 242));
        p.setPen(QPen(QColor(255, 255, 255, 18), 1.1));
        p.setBrush(ig);
      }
      p.drawRoundedRect(r, 16, 16);

      // Source pictogram
      QRectF iconBox(r.left() + 24, r.center().y() - 26, 52, 52);
      p.setPen(QPen(QColor(255, 255, 255, 26), 1.0));
      p.setBrush(QColor(0, 0, 0, 115));
      p.drawRoundedRect(iconBox, 12, 12);

      drawInputPictogram(p, iter.value(), iconBox.center(), active ? QColor(0x38BDF8) : QColor(0xCBD5E1));

      // Source name + AUX1..AUX5
      QFont titleFont("Sans", 15, QFont::Bold);
      p.setFont(titleFont);
      p.setPen(QColor(0xF1F5F9));
      p.drawText(QRectF(iconBox.right() + 20, r.top() + 24, 260, 32), Qt::AlignLeft | Qt::AlignVCenter, iter.value());

      QFont auxFont("Monospace", 10, QFont::Normal);
      p.setFont(auxFont);
      p.setPen(QColor(0x94A3B8));
      p.drawText(QRectF(iconBox.right() + 20, r.top() + 58, 200, 24), Qt::AlignLeft | Qt::AlignVCenter, "AUX" + QString::number(static_cast<qint32>(iter.key()) + 1));

      if (active)
      {
        QRectF actPill(r.right() - 122, r.center().y() - 13, 74, 26);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(14, 165, 233, 52));
        p.drawRoundedRect(actPill, 6, 6);
        QFont actFont("Monospace", 9, QFont::Bold);
        p.setFont(actFont);
        p.setPen(QColor(0x7DD3FC));
        p.drawText(actPill, Qt::AlignCenter, "ACTIVE");
      }

      // Status LED indicator
      p.setPen(Qt::NoPen);
      p.setBrush(active ? QColor(0x38BDF8) : QColor(0x334155));
      p.drawEllipse(QPointF(r.right() - 28, r.center().y()), 6, 6);
    }
  }

  void WindowHome::drawInputPictogram(QPainter &p, const QString &name, const QPointF &c, const QColor &col)
  {
    p.setPen(QPen(col, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);

    if (name == "TV")
    {
      p.drawRoundedRect(QRectF(c.x() - 11, c.y() - 9, 22, 14), 2, 2);
      p.drawLine(QPointF(c.x() - 5, c.y() + 9), QPointF(c.x() + 5, c.y() + 9));
      p.drawLine(QPointF(c.x(), c.y() + 5), QPointF(c.x(), c.y() + 9));
    }
    else if (name == "Spotify")
    {
      p.drawEllipse(c, 11, 11);
      p.drawArc(QRectF(c.x() - 7, c.y() - 5, 14, 8), 30 * 16, 120 * 16);
      p.drawArc(QRectF(c.x() - 6, c.y() - 1, 12, 7), 30 * 16, 120 * 16);
      p.drawArc(QRectF(c.x() - 5, c.y() + 3, 10, 6), 30 * 16, 120 * 16);
    }
    else if (name == "CD")
    {
      p.drawEllipse(c, 11, 11);
      p.drawEllipse(c, 3.5, 3.5);
    }
    else if (name == "Bluetooth")
    {
      QPainterPath bt;
      bt.moveTo(c.x() - 5, c.y() - 6);
      bt.lineTo(c.x() + 5, c.y() + 5);
      bt.lineTo(c.x(), c.y() + 11);
      bt.lineTo(c.x(), c.y() - 11);
      bt.lineTo(c.x() + 5, c.y() - 5);
      bt.lineTo(c.x() - 5, c.y() + 6);
      p.drawPath(bt);
    }
    else if (name == "PC")
    {
      p.drawRoundedRect(QRectF(c.x() - 10, c.y() - 8, 20, 13), 2, 2);
      p.drawLine(QPointF(c.x() - 11, c.y() + 9), QPointF(c.x() + 11, c.y() + 9));
    }
  }

  QRectF WindowHome::inputCardRect(qint32 idx) const
  {
    double y = 236.0 + idx * (110.0 + 13.0);
    return QRectF(1196, y, 652, 110);
  }

  QString WindowHome::formatDb(qint32 val) const
  {
    return val > 0 ? QString("+%1").arg(val) : QString::number(val);
  }

  void WindowHome::clockBoxRefresh()
  {
    QTime currentTime = QTime::currentTime();

    if (currentTime.minute() != clockBoxMinute)
    {
      clockBoxMinute = currentTime.minute();
      update(clockBox.toAlignedRect());
    }
  }

  void WindowHome::changeVolumeBy(qint32 delta)
  {
    qint32 next = qBound(static_cast<qint32>(Parameters::ParametersAudio::volumeMin),
                         volumeGet() + delta,
                         static_cast<qint32>(Parameters::ParametersAudio::volumeMax));
    emit signalVolumeChangeBy(next);
  }

  void WindowHome::updateVolumeFromPoint(const QPointF &pt)
  {
    QPointF center(592.0, 624.0);
    double dx = pt.x() - center.x();
    double dy = pt.y() - center.y();

    double deg = std::atan2(dy, dx) * 180.0 / M_PI;
    if (deg < 0.0)
    {
      deg += 360.0;
    }

    // Dial range: 135 deg (-80 dB) -> 405 deg (+15 dB), total 270 deg sweep
    double rel = deg - 135.0;
    if (rel < 0.0)
    {
      rel += 360.0;
    }

    if (rel > 270.0)
    {
      rel = (rel < 315.0) ? 270.0 : 0.0;
    }

    const double minDb = static_cast<double>(Parameters::ParametersAudio::volumeMin);
    const double spanDb = static_cast<double>(Parameters::ParametersAudio::volumeMax) - minDb;

    double ratio = rel / 270.0;
    qint32 db = static_cast<qint32>(std::round(minDb + ratio * spanDb));
    changeVolumeBy(db - volumeGet());
  }

  void WindowHome::volumeOnHoldDelayExpired()
  {
    if (volumeOnHoldDelayTimer != nullptr)
    {
      volumeOnHoldDelayTimer->stop();
      if (volumeHoldStepDir != 0)
      {
        if (volumeRepeatTimer != nullptr)
        {
          volumeRepeatTimer->start(volumeRepeatTime);
        }
      }
    }
  }

  void WindowHome::volumeRepeatExpired()
  {
    if (volumeRepeatTimer != nullptr)
    {
      changeVolumeBy(volumeHoldStepDir);
    }
  }

}

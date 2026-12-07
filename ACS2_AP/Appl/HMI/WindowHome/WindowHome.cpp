#include "WindowHome.h"

#include <QRectF>
#include <QLinearGradient>
#include <QDate>
#include <QDateTime>
#include <QTime>
#include <cmath>

namespace HMI
{
  const QRectF WindowHome::topHeaderRect{44, 36, 1832, 92};
  const QRectF WindowHome::audioSettingsBtnRect{1264, 54, 232, 56};
  const QRectF WindowHome::settingsBtnRect{1510, 54, 166, 56};
  const QRectF WindowHome::standbyBtnRect{1690, 54, 158, 56};
  const QRectF WindowHome::clockBox{755, 54, 410, 56};

  WindowHome::WindowHome(QWidget *parent, const QString &bmpFolderPath, const WindowType windowType)
    : WindowMain{parent, bmpFolderPath, windowType },
      clockBoxSecond{-1},
      clockBoxRefreshTimer{nullptr}
  {
    clockBoxRefreshTimer = ApplUtils::timerCyclic(this, [this]() { this->clockBoxRefresh(); });
  }

  void WindowHome::paintContent(QPainter &p, const QRect &dirtyRect)
  {
    if (dirtyRect.intersects(topHeaderRect.toAlignedRect()))
    {
      drawTopHeader(p);
    }
  }

  void WindowHome::showContent()
  {
    clockBoxSecond = -1;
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

  void WindowHome::clockBoxRefresh()
  {
    QTime currentTime = QTime::currentTime();

    if (currentTime.second() != clockBoxSecond)
    {
      clockBoxSecond = currentTime.second();
      update(clockBox.toAlignedRect());
    }
  }

}

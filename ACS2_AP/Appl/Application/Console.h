#ifndef CONSOLE_H
#define CONSOLE_H

#include <QObject>
#include <QString>
#include <QFile>
#include <memory>

namespace Appl
{
  class Console : public QObject
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(Console)

    public:
      explicit Console(QObject *parent, QString filePath);

    private:
      void init();
      void createFile();

      static constexpr quint32 maxFileSize = 10000000;

      QString filePath;
      std::unique_ptr<QFile> file;
      quint32 fileCounter;

    public slots:
      void print(QString text);
  };
}
#endif // CONSOLE_H

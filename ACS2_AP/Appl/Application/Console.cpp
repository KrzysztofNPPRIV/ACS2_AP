#include "Console.h"

#include <QDateTime>
#include <QDir>
#include <iostream>
#include <stdexcept>

namespace Appl
{

  Console::Console(QObject *parent, QString filePath)
    : QObject{parent},
      filePath{filePath},
      fileCounter{0}
  {
    init();
  }

  void Console::init()
  {
    if (!file.get())
    {
      filePath += "/" + QDateTime::currentDateTime().toString("yy.MM.dd/hh.mm.ss");
      QDir folder{filePath};
      if (folder.mkpath("."))
      {
        createFile();
      }
      else
      {
        throw std::runtime_error("Console mkpath failure");
      }
    }
  }

  void Console::createFile()
  {
    if (!file.get())
    {
      QDir pathDir(filePath);
      if (pathDir.exists())
      {
        ++fileCounter;
        file.reset(new QFile(filePath + "/ACS2_" + QString::number(fileCounter) + ".log"));
      }
    }
  }

  void Console::print(QString text)
  {
    const QString line = QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss") + " " + text;
    const QByteArray utf8Line = line.toUtf8();
    std::cout << utf8Line.constData() << "\r\n";

    if (file)
    {
      if (file->open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Append))
      {
        file->write(utf8Line);
        file->write("\n");
        file->close();

        if (file->size() > maxFileSize)
        {
          file.reset();
          createFile();
        }
      }
    }
  }

}

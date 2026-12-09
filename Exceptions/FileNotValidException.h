
#ifndef FILENOTVALIDEXCEPTION_H
#define FILENOTVALIDEXCEPTION_H

#include "FileException.h"


class FileNotValidException : public FileException {

public:
    explicit FileNotValidException (const QString &path) : FileException(path, QString("Not Valid devices")) {}
    explicit FileNotValidException (const QString &path, const int &line_no, const QString &IP) : FileException(path, QString("Not Valid IP_Address: %1 at Line No. %2").arg(IP).arg(line_no)) {}

    void raise() const override {
        throw *this;
    }
    FileNotValidException *clone() const override{
        return new FileNotValidException(*this);
    }


};

#endif

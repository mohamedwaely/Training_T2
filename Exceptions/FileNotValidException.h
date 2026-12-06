
#ifndef FILENOTVALIDEXCEPTION_H
#define FILENOTVALIDEXCEPTION_H

#include "FileException.h"


class FileNotValidException : public FileException {

public:
    explicit FileNotValidException (const QString &path) : FileException(path, QString("Not Valid devices")) {}

    void raise() const override {
        throw *this;
    }
    FileNotValidException *clone() const override{
        return new FileNotValidException(*this);
    }


};

#endif

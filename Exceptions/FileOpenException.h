
#ifndef FILEOPENEXCEPTION_H
#define FILEOPENEXCEPTION_H

#include "FileException.h"

#include <QException>

class FileOpenException : public FileException {

public:
    FileOpenException (const QString &path, const QString &reason) : FileException(path, QStringLiteral("Cannot Open the File %1 %2").arg(path, reason)) {}

    void raise() const override {
        throw *this;
    }
    FileOpenException *clone() const override{
        return new FileOpenException(*this);
    }


};

#endif

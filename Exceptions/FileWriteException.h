
#ifndef FILEWRITEEXCEPTION_H
#define FILEWRITEEXCEPTION_H

#include "FileException.h"

#include <QException>

class FileWriteException : public FileException {

public:
    FileWriteException (const QString &path, const QString &reason) : FileException(path, QStringLiteral("Cannot Write the File %1 %2").arg(path, reason)) {}

    void raise() const override {
        throw *this;
    }
    FileWriteException *clone() const override{
        return new FileWriteException(*this);
    }


};

#endif

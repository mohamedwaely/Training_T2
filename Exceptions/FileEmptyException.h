
#ifndef FILEEMPTYEXCEPTION_H
#define FILEEMPTYEXCEPTION_H

#include "FileException.h"

class FileEmptyException : public FileException {

public:
    explicit FileEmptyException (const QString &path) : FileException(path, QString("Empty File Found")) {}

    void raise() const override {
        throw *this;
    }
    FileEmptyException *clone() const override{
        return new FileEmptyException(*this);
    }


};

#endif


#ifndef FILENOTFOUNDEXCEPTION_H
#define FILENOTFOUNDEXCEPTION_H

#include "FileException.h"


class FileNotFoundException : public FileException {

public:
    explicit FileNotFoundException (const QString &path) : FileException(path, QString("File Not Found at %1").arg(path)) {}

    void raise() const override {
        throw *this;
    }
    FileNotFoundException *clone() const override{
        return new FileNotFoundException(*this);
    }


};

#endif

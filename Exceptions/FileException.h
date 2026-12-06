
#ifndef FILEEXCEPTION_H
#define FILEEXCEPTION_H

#include <QException>

class FileException : public QException {

public:
    FileException (const QString &path, const QString &message) : _Path(path), _Message(message) {}

    void raise() const override {
        throw *this;
    }
    FileException *clone() const override{
        return new FileException(*this);
    }

    QString Path() const {
        return _Path;
    }
    QString Message() const {
        return _Message;
    }


private:
    QString _Path;
    QString _Message;

};

#endif

#pragma once

#include <QObject>
#include <QString>

class ErrorViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString message READ message NOTIFY messageChanged)

public:
    explicit ErrorViewModel(QObject *parent = nullptr)
        : QObject(parent)
    {}

    Q_INVOKABLE void report(const QString &message)
    {
        m_message = message;
        emit messageChanged();
    }

    Q_INVOKABLE void clear()
    {
        m_message.clear();
        emit messageChanged();
    }

    QString message() const { return m_message; }

signals:
    void messageChanged();

private:
    QString m_message;
};

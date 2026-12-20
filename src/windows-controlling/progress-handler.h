#ifndef PROGRESS_HANDLER_H
#define PROGRESS_HANDLER_H

#include <QObject>
#include <QString>

class ProgressHandler : public QObject
{
    Q_OBJECT

    Q_PROPERTY(double progress READ progress WRITE setProgress NOTIFY progressChanged)
    Q_PROPERTY(QString processMessage READ processMessage WRITE setProcessMessage NOTIFY processMessageChanged)
    Q_PROPERTY(bool active READ isActive WRITE setActive NOTIFY activeChanged)

public:
    explicit ProgressHandler(QObject* parent = nullptr);
    ~ProgressHandler() override = default;

    ProgressHandler(const ProgressHandler&) = delete;
    ProgressHandler& operator=(const ProgressHandler&) = delete;
    ProgressHandler(ProgressHandler&&) = delete;
    ProgressHandler& operator=(ProgressHandler&&) = delete;

    [[nodiscard]] double progress() const noexcept;
    [[nodiscard]] bool isActive() const noexcept;
    [[nodiscard]] const QString& processMessage() const noexcept;

public slots:
    void addProgressValue(double value);
    void setProgress(double newProgress);
    void setActive(bool active);
    void setProcessMessage(const QString& message);
    void reset();

signals:
    void progressChanged(const double&);
    void processMessageChanged(const QString& message);
    void activeChanged(bool active);

private:
    double m_progress = 0.0;
    bool m_active = false;
    QString m_processMessage = QStringLiteral("None");
};

#endif // PROGRESS_HANDLER_H

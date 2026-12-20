#include "progress-handler.h"

#include <algorithm>
#include <QtGlobal>

ProgressHandler::ProgressHandler(QObject* parent)
    : QObject(parent)
{}

double ProgressHandler::progress() const noexcept
{
    return m_progress;
}

bool ProgressHandler::isActive() const noexcept
{
    return m_active;
}

const QString& ProgressHandler::processMessage() const noexcept
{
    return m_processMessage;
}

void ProgressHandler::addProgressValue(double value)
{
    setProgress(m_progress + value);
}

void ProgressHandler::setProgress(double newProgress)
{
    const double clamped = std::clamp(newProgress, 0.0, 1.0);
    if (qFuzzyCompare(m_progress, clamped))
        return;

    m_progress = clamped;
    emit progressChanged(m_progress);
}

void ProgressHandler::setActive(bool active)
{
    if (m_active == active)
        return;

    m_active = active;
    emit activeChanged(m_active);
}

void ProgressHandler::setProcessMessage(const QString& message)
{
    if (m_processMessage == message)
        return;

    m_processMessage = message;
    emit processMessageChanged(m_processMessage);
}

void ProgressHandler::reset()
{
    setProgress(0.0);
    setActive(false);
    setProcessMessage(QStringLiteral("None"));
}

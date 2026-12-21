#include "context-manager.h"

ContextManager& ContextManager::instance()
{
    static ContextManager instance;
    return instance;
}

std::shared_ptr<const QList<FacultyDirection>> ContextManager::facultyDirections() const noexcept
{
    return m_facultyDirections;
}

std::shared_ptr<const QList<Applicant>> ContextManager::applicants() const noexcept
{
    return m_applicants;
}

const QString& ContextManager::currentChosenFacultyName() const noexcept
{
    return m_currentChosenFacultyName;
}

const QString& ContextManager::currentChosenDirectionName() const noexcept
{
    return m_currentChosenDirectionName;
}

const QString& ContextManager::currentTableName() const noexcept
{
    return m_currentTableName;
}

const QString& ContextManager::currentTablePath() const noexcept
{
    return m_currentTablePath;
}

const QString& ContextManager::droppedTablePath() const noexcept
{
    return m_droppedTablePath;
}

const QString& ContextManager::droppedTableName() const noexcept
{
    return m_droppedTableName;
}

const QString& ContextManager::currentTablePresetName() const noexcept
{
    return m_currentTablePresetName;
}

const QString& ContextManager::appVersion() const noexcept
{
    return m_appVersion;
}

void ContextManager::setFacultyDirections(std::shared_ptr<const QList<FacultyDirection>> facultyDirections)
{
    if (m_facultyDirections == facultyDirections)
        return;
    m_facultyDirections = std::move(facultyDirections);
    emit facultyDirectionsChanged(m_facultyDirections);
}

void ContextManager::setApplicants(std::shared_ptr<const QList<Applicant>> applicants)
{
    if (m_applicants == applicants)
        return;
    m_applicants = std::move(applicants);
    emit applicantsChanged(m_applicants);
}

void ContextManager::setCurrentChosenFacultyName(const QString& name)
{
    if (m_currentChosenFacultyName == name)
        return;
    m_currentChosenFacultyName = name;
    emit currentChosenFacultyNameChanged(m_currentChosenFacultyName);
}

void ContextManager::setCurrentChosenDirectionName(const QString& name)
{
    if (m_currentChosenDirectionName == name)
        return;
    m_currentChosenDirectionName = name;
    emit currentChosenDirectionNameChanged(m_currentChosenDirectionName);
}

void ContextManager::setCurrentTableName(const QString& name)
{
    if (m_currentTableName == name)
        return;
    m_currentTableName = name;
    emit currentTableNameChanged(m_currentTableName);
}

void ContextManager::setCurrentTablePath(const QString& path)
{
    if (m_currentTablePath == path)
        return;
    m_currentTablePath = path;
    emit currentTablePathChanged(m_currentTablePath);
}

void ContextManager::setDroppedTablePath(const QString& path)
{
    if (m_droppedTablePath == path)
        return;
    m_droppedTablePath = path;
    emit droppedTablePathChanged(m_droppedTablePath);
}

void ContextManager::setDroppedTableName(const QString& name)
{
    if (m_droppedTableName == name)
        return;
    m_droppedTableName = name;
    emit droppedTableNameChanged(m_droppedTableName);
}

void ContextManager::setCurrentTablePresetName(const QString& name)
{
    if (m_currentTablePresetName == name)
        return;
    m_currentTablePresetName = name;
    emit currentTablePresetNameChanged(m_currentTablePresetName);
}

void ContextManager::setAppVersion(const QString& version)
{
    if (m_appVersion == version)
        return;
    m_appVersion = version;
    emit appVersionChanged(m_appVersion);
}

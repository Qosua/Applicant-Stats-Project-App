#ifndef APPLICANTSTATSPROJECT_CONTEXTMANAGER_H
#define APPLICANTSTATSPROJECT_CONTEXTMANAGER_H

#include <memory>

#include <QList>
#include <QObject>
#include <QString>

#include "../applicants-faculty-priority/faculty-direction.h"

class ContextManager : public QObject
{
    Q_OBJECT

public:
    static ContextManager& instance();

    ContextManager(const ContextManager&) = delete;
    ContextManager& operator=(const ContextManager&) = delete;
    ContextManager(ContextManager&&) = delete;
    ContextManager& operator=(ContextManager&&) = delete;

    std::shared_ptr<const QList<FacultyDirection>> facultyDirections() const noexcept;
    std::shared_ptr<const QList<Applicant>> applicants() const noexcept;
    const QString& currentChosenFacultyName() const noexcept;
    const QString& currentChosenDirectionName() const noexcept;
    const QString& currentTableName() const noexcept;
    const QString& currentTablePath() const noexcept;
    const QString& currentTablePresetName() const noexcept;
    const QString& appVersion() const noexcept;

public slots:
    void setFacultyDirections(std::shared_ptr<const QList<FacultyDirection>> facultyDirections);
    void setApplicants(std::shared_ptr<const QList<Applicant>> applicants);
    void setCurrentChosenFacultyName(const QString& name);
    void setCurrentChosenDirectionName(const QString& name);
    void setCurrentTableName(const QString& name);
    void setCurrentTablePath(const QString& path);
    void setCurrentTablePresetName(const QString& name);
    void setAppVersion(const QString& version);

signals:
    void facultyDirectionsChanged(std::shared_ptr<const QList<FacultyDirection>> facultyDirections);
    void applicantsChanged(std::shared_ptr<const QList<Applicant>> applicants);
    void currentChosenFacultyNameChanged(const QString& name);
    void currentChosenDirectionNameChanged(const QString& name);
    void currentTableNameChanged(const QString& name);
    void currentTablePathChanged(const QString& path);
    void currentTablePresetNameChanged(const QString& name);
    void appVersionChanged(const QString& version);

private:
    ContextManager() = default;
    ~ContextManager() override = default;

    std::shared_ptr<const QList<FacultyDirection>> m_facultyDirections = nullptr;
    std::shared_ptr<const QList<Applicant>> m_applicants = nullptr;
    QString m_currentChosenFacultyName = QString();
    QString m_currentChosenDirectionName = QString();
    QString m_currentTableName = "NO CURRENT TABLE";
    QString m_currentTablePath = "NO CURRENT TABLE PATH";
    QString m_currentTablePresetName = "NO TABLE PRESET";
    QString m_appVersion = "NO APP VERSION";
};

#endif //APPLICANTSTATSPROJECT_CONTEXTMANAGER_H
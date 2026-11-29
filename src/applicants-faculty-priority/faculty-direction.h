#ifndef FACULTY_DIRECTION_H
#define FACULTY_DIRECTION_H

#include <algorithm>

#include "applicant.h"
#include "namespaces.h"

class FacultyDirection
{
public:
    FacultyDirection() noexcept = default;

    [[nodiscard]] const QString& name() const noexcept;
    void setName(const QString& newName) noexcept;

    [[nodiscard]] const QString& division() const noexcept;
    void setDivision(const QString& newDivision) noexcept;

    [[nodiscard]] uint32_t capacity() const noexcept;
    void setCapacity(uint32_t newCapacity) noexcept;

    [[nodiscard]] const QString& code() const noexcept;
    void setCode(const QString& newCode) noexcept;

    [[nodiscard]] const StudyForm& studyForm() const noexcept;
    void setStudyForm(const StudyForm& newStudyForm) noexcept;

    [[nodiscard]] const StudyType& studyType() const noexcept;
    void setStudyType(const StudyType& newType) noexcept;

    [[nodiscard]] const QList<QPair<PriorityInfo, Applicant>>& pool() const noexcept;
    void setPool(const QList<QPair<PriorityInfo, Applicant>>& newPool) noexcept;
    void addToPool(const PriorityInfo& priority, const Applicant& applicant) noexcept;

    [[nodiscard]] bool isAbleToAdd(const PriorityInfo& priority) const noexcept;

    [[nodiscard]] QPair<PriorityInfo, Applicant*> getUnsuitableApplicant() noexcept;

    [[nodiscard]] uint32_t getPoolSize() const noexcept;

    friend QDataStream& operator<<(QDataStream& out, const FacultyDirection& p) noexcept;
    friend QDataStream& operator>>(QDataStream& in, FacultyDirection& p) noexcept;

private:
    uint32_t m_capacity = 0;
    QString m_division;
    QString m_name;
    QString m_code;
    StudyForm m_studyForm = StudyForm::Uninitialized; // Personal, Personal-NotPersonal,...
    StudyType m_studyType = StudyType::Uninitialized; // Budget, NonBudget,...
    QList<QPair<PriorityInfo, Applicant>> m_pool;
};

#endif // FACULTY_DIRECTION_H

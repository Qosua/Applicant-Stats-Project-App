#ifndef APPLICANTSTATSPROJECT_PRIORITYINFO_H
#define APPLICANTSTATSPROJECT_PRIORITYINFO_H

#include "namespaces.h"
#include "qdebug.h"

class PriorityInfo
{
public:
    PriorityInfo() noexcept = default;

    [[nodiscard]] bool operator==(const PriorityInfo& copy) const noexcept;
    [[nodiscard]] bool operator!=(const PriorityInfo& copy) const noexcept;
    [[nodiscard]] bool operator<(const PriorityInfo& copy) const noexcept;
    [[nodiscard]] bool operator>(const PriorityInfo& copy) const noexcept;
    [[nodiscard]] bool operator<=(const PriorityInfo& copy) const noexcept;
    [[nodiscard]] bool operator>=(const PriorityInfo& copy) const noexcept;

    [[nodiscard]] uint32_t egeScore() const noexcept;
    void setEgeScore(uint32_t newEgeScore) noexcept;

    [[nodiscard]] uint32_t egeAdditionalScore() const noexcept;
    void setEgeAdditionalScore(uint32_t newEgeAdditionalScore) noexcept;

    [[nodiscard]] uint32_t priorityNumber() const noexcept;
    void setPriorityNumber(uint32_t newPriorityNumber) noexcept;

    [[nodiscard]] const QString& code() const noexcept;
    void setCode(const QString& newCode) noexcept;

    [[nodiscard]] const QString& name() const noexcept;
    void setName(const QString& newName) noexcept;

    [[nodiscard]] const QList<uint32_t>& subjectScores() const noexcept;
    void setSubjectScores(const QList<uint32_t>& newSubjectScores) noexcept;
    void addSubject(uint32_t score) noexcept;

    [[nodiscard]] const QString& id() const noexcept;
    void setId(const QString& newId) noexcept;

    [[nodiscard]] bool admissionFlag() const noexcept;
    void setAdmissionFlag(bool newAdmissionsFlag) noexcept;

    [[nodiscard]] bool isBVI() const noexcept;
    void setIsBVI(bool newIsBVI) noexcept;

    [[nodiscard]] const QString& division() const noexcept;
    void setDivision(const QString& newDivision) noexcept;

    [[nodiscard]] StudyForm studyForm() const noexcept;
    void setStudyForm(const StudyForm& newStudyForm) noexcept;

    [[nodiscard]] StudyType studyType() const noexcept;
    void setStudyType(const StudyType& newType) noexcept;

    friend QDataStream& operator<<(QDataStream& out, const PriorityInfo& p) noexcept;
    friend QDataStream& operator>>(QDataStream& in, PriorityInfo& p) noexcept;

private:
    QString m_id;
    uint32_t m_egeScore = 0;
    uint32_t m_egeAdditionalScore = 0;
    uint32_t m_priorityNumber = 0;
    QString m_code;
    QString m_name;
    QString m_division;
    QList<uint32_t> m_subjectScores;
    bool m_admissionFlag = false;
    bool m_isBVI = false;
    StudyForm m_studyForm = StudyForm::Uninitialized; // Personal, Personal-NotPersonal,...
    StudyType m_studyType = StudyType::Uninitialized; // Budget, NonBudget,...
};

#endif // APPLICANTSTATSPROJECT_PRIORITYINFO_H

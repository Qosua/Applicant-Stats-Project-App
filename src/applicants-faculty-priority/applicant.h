#ifndef APPLICANT_H
#define APPLICANT_H

#include "namespaces.h"
#include "priority-info.h"
#include "qdebug.h"

class Applicant
{
public:
    Applicant() noexcept = default;

    bool operator==(const Applicant& copy) const noexcept;

    [[nodiscard]] const QList<PriorityInfo>& priorities() const noexcept;
    void setPriorities(const QList<PriorityInfo>& newPriorities) noexcept;
    void addPriority(const PriorityInfo& info) noexcept;
    void deletePriority(StudyType flag) noexcept;
    void deleteFirstPriority() noexcept;
    void clearPriorities() noexcept;

    [[nodiscard]] QString id() const noexcept;
    void setId(QString newId) noexcept;

    [[nodiscard]] const QString& phoneNumber() const noexcept;
    void setPhoneNumber(const QString& newPhoneNumber) noexcept;

    [[nodiscard]] const QString& email() const noexcept;
    void setEmail(const QString& newEmail) noexcept;

    [[nodiscard]] const QString& FIO() const noexcept;
    void setFIO(const QString& newFIO) noexcept;

    friend QDataStream& operator<<(QDataStream& out, const Applicant& p) noexcept;
    friend QDataStream& operator>>(QDataStream& in, Applicant& p) noexcept;

private:
    QString m_id;
    QList<PriorityInfo> m_priorities;
    QString m_phoneNumber;
    QString m_email;
    QString m_FIO;
};
#endif // APPLICANT_H

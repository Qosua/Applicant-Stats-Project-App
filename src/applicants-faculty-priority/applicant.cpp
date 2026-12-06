#include "applicant.h"

QString Applicant::id() const noexcept
{
    return m_id;
}

void Applicant::setId(QString newId) noexcept
{
    m_id = newId;
}

const QList<PriorityInfo>& Applicant::priorities() const noexcept
{
    return m_priorities;
}

void Applicant::setPriorities(const QList<PriorityInfo>& newPriorities) noexcept
{
    m_priorities = newPriorities;
}

void Applicant::addPriority(const PriorityInfo& info) noexcept
{
    m_priorities.append(info);

    std::sort(m_priorities.begin(), m_priorities.end(), [](const PriorityInfo& info1, const PriorityInfo& info2) {
        if ((info1.studyType() == StudyType::Budget or info1.studyType() == StudyType::NonBudget)
            and (info2.studyType() != StudyType::Budget and info2.studyType() != StudyType::NonBudget))
            return false;
        else if (
            (info1.studyType() == StudyType::Budget or info1.studyType() == StudyType::NonBudget)
            and (info2.studyType() == StudyType::Budget or info2.studyType() == StudyType::NonBudget))
            return (info1.priorityNumber() < info2.priorityNumber());
        else if (
            (info1.studyType() != StudyType::Budget and info1.studyType() != StudyType::NonBudget)
            and (info2.studyType() == StudyType::Budget or info2.studyType() == StudyType::NonBudget))
            return true;
        else
            return (info1.priorityNumber() < info2.priorityNumber());
    });
}

void Applicant::deletePriority(StudyType flag) noexcept
{
    switch (flag) {
    case StudyType::NoOne:
        return;
        break;
    case StudyType::Error:
        qCritical() << "StudyType::Error is meaningless here";
        break;
    case StudyType::Uninitialized:
        qCritical() << "StudyType::Uninitialized is meaningless here";
        break;
    default:;
    }

    for (int i = 0; i < m_priorities.size(); ++i) {
        if (m_priorities[i].studyType() == flag) {
            m_priorities.removeOne(m_priorities[i]);
            --i;
        }
    }
}

void Applicant::deleteFirstPriority() noexcept
{
    if (!m_priorities.isEmpty())
        m_priorities.removeFirst();
}

void Applicant::clearPriorities() noexcept
{
    m_priorities.clear();
}

const QString& Applicant::phoneNumber() const noexcept
{
    return m_phoneNumber;
}

void Applicant::setPhoneNumber(const QString& newPhoneNumber) noexcept
{
    m_phoneNumber = newPhoneNumber;
}

const QString& Applicant::email() const noexcept
{
    return m_email;
}

void Applicant::setEmail(const QString& newEmail) noexcept
{
    m_email = newEmail;
}

const QString& Applicant::FIO() const noexcept
{
    return m_FIO;
}

void Applicant::setFIO(const QString& newFIO) noexcept
{
    m_FIO = newFIO;
}

QDataStream& operator<<(QDataStream& out, const Applicant& p) noexcept
{
    out << p.m_id;
    out << p.m_priorities;
    out << p.m_email;
    out << p.m_phoneNumber;
    out << p.m_FIO;

    return out;
}

QDataStream& operator>>(QDataStream& in, Applicant& p) noexcept
{
    in >> p.m_id;
    in >> p.m_priorities;
    in >> p.m_email;
    in >> p.m_phoneNumber;
    in >> p.m_FIO;
    return in;
}

bool Applicant::operator==(const Applicant& copy) const noexcept
{
    return (
        m_id == copy.m_id and m_priorities == copy.m_priorities and m_FIO == copy.m_FIO and m_email == copy.m_email
        and m_phoneNumber == copy.m_phoneNumber);
}

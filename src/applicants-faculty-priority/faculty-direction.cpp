#include "faculty-direction.h"

const QString& FacultyDirection::name() const noexcept
{
    return m_name;
}

void FacultyDirection::setName(const QString& newName) noexcept
{
    m_name = newName;
}

const QString& FacultyDirection::division() const noexcept
{
    return m_division;
}

void FacultyDirection::setDivision(const QString& newName) noexcept
{
    m_division = newName;
}

uint32_t FacultyDirection::capacity() const noexcept
{
    return m_capacity;
}

void FacultyDirection::setCapacity(uint32_t newCapacity) noexcept
{
    m_capacity = newCapacity;
}

const QString& FacultyDirection::code() const noexcept
{
    return m_code;
}

void FacultyDirection::setCode(const QString& newCode) noexcept
{
    m_code = newCode;
}

const StudyForm& FacultyDirection::studyForm() const noexcept
{
    return m_studyForm;
}

void FacultyDirection::setStudyForm(const StudyForm& newStudyForm) noexcept
{
    m_studyForm = newStudyForm;
}

const StudyType& FacultyDirection::studyType() const noexcept
{
    return m_studyType;
}

void FacultyDirection::setStudyType(const StudyType& newType) noexcept
{
    m_studyType = newType;
}

const QList<QPair<PriorityInfo, Applicant>>& FacultyDirection::pool() const noexcept
{
    return m_pool;
}

void FacultyDirection::setPool(const QList<QPair<PriorityInfo, Applicant>>& newPool) noexcept
{
    m_pool = newPool;
}

void FacultyDirection::addToPool(const PriorityInfo& priority, const Applicant& applicant) noexcept
{
    m_pool.append({priority, applicant});

    std::sort(
        m_pool.begin(),
        m_pool.end(),
        [](const QPair<PriorityInfo, Applicant>& priority1, const QPair<PriorityInfo, Applicant>& priority2) {
            return (priority1.first <= priority2.first);
        });
}

bool FacultyDirection::isAbleToAdd(const PriorityInfo& priority) const noexcept
{
    if (m_capacity <= 0)
        return false;

    if (m_name != priority.name() or m_code != priority.code() or m_studyForm != priority.studyForm()
        or m_studyType != priority.studyType()) {
        return false;
    }

    if (m_capacity - m_pool.size() > 0)
        return true;

    // if(m_pool.first().first == priority)
    //     return false;

    if (m_pool.size() >= m_capacity and m_pool.first().first > priority)
        return false;
    else
        return true;
}

QPair<PriorityInfo, Applicant*> FacultyDirection::getUnsuitableApplicant() noexcept
{
    if (m_pool.size() > m_capacity) {
        Applicant* applicant = new Applicant;
        *applicant = m_pool.first().second;

        PriorityInfo temp = m_pool.first().first;
        m_pool.removeFirst();

        return {temp, applicant};
    }

    return {PriorityInfo(), nullptr};
}

uint32_t FacultyDirection::getPoolSize() const noexcept
{
    return static_cast<uint32_t>(m_pool.size());
}

QDataStream& operator<<(QDataStream& out, const FacultyDirection& p) noexcept
{
    out << p.m_capacity;
    out << p.m_name;
    out << p.m_code;
    out << p.m_studyForm;
    out << p.m_studyType;
    out << p.m_pool;
    out << p.m_division;
    return out;
}
QDataStream& operator>>(QDataStream& in, FacultyDirection& p) noexcept
{
    in >> p.m_capacity;
    in >> p.m_name;
    in >> p.m_code;
    in >> p.m_studyForm;
    in >> p.m_studyType;
    in >> p.m_pool;
    in >> p.m_division;
    return in;
}
#include "priority-info.h"

uint32_t PriorityInfo::egeAdditionalScore() const noexcept
{
    return m_egeAdditionalScore;
}

void PriorityInfo::setEgeAdditionalScore(uint32_t newEgeAdditionalScore) noexcept
{
    m_egeAdditionalScore = newEgeAdditionalScore;
}

uint32_t PriorityInfo::priorityNumber() const noexcept
{
    return m_priorityNumber;
}

void PriorityInfo::setPriorityNumber(uint32_t newPriorityNumber) noexcept
{
    m_priorityNumber = newPriorityNumber;
}

const QString& PriorityInfo::code() const noexcept
{
    return m_code;
}

void PriorityInfo::setCode(const QString& newCode) noexcept
{
    m_code = newCode;
}

const QString& PriorityInfo::name() const noexcept
{
    return m_name;
}

void PriorityInfo::setName(const QString& newName) noexcept
{
    m_name = newName;
}

StudyForm PriorityInfo::studyForm() const noexcept
{
    return m_studyForm;
}

void PriorityInfo::setStudyForm(const StudyForm& newStudyForm) noexcept
{
    m_studyForm = newStudyForm;
}

StudyType PriorityInfo::studyType() const noexcept
{
    return m_studyType;
}

void PriorityInfo::setStudyType(const StudyType& newType) noexcept
{
    m_studyType = newType;
}

QDataStream& operator<<(QDataStream& out, const PriorityInfo& p) noexcept
{
    out << p.m_id;
    out << p.m_egeScore;
    out << p.m_egeAdditionalScore;
    out << p.m_priorityNumber;
    out << p.m_code;
    out << p.m_name;
    out << p.m_division;
    out << p.m_subjectScores;
    out << p.m_admissionFlag;
    out << p.m_isBVI;
    out << static_cast<qint32>(p.m_studyForm);
    out << static_cast<qint32>(p.m_studyType);
    return out;
}

QDataStream& operator>>(QDataStream& in, PriorityInfo& p) noexcept
{
    uint32_t studyForm, studyType;
    in >> p.m_id;
    in >> p.m_egeScore;
    in >> p.m_egeAdditionalScore;
    in >> p.m_priorityNumber;
    in >> p.m_code;
    in >> p.m_name;
    in >> p.m_division;
    in >> p.m_subjectScores;
    in >> p.m_admissionFlag;
    in >> p.m_isBVI;
    in >> studyForm;
    in >> studyType;
    p.m_studyForm = static_cast<StudyForm>(studyForm);
    p.m_studyType = static_cast<StudyType>(studyType);
    return in;
}

const QList<uint32_t>& PriorityInfo::subjectScores() const noexcept
{
    return m_subjectScores;
}

void PriorityInfo::setSubjectScores(const QList<uint32_t>& newSubjectScores) noexcept
{
    m_subjectScores = newSubjectScores;
}

void PriorityInfo::addSubject(uint32_t score) noexcept
{
    m_subjectScores.append(score);
    if (m_subjectScores.size() > 3)
        qDebug() << "WARNING SUBJECTS COUNT MORE THAN 3" << __FILE__ << ":" << __LINE__;
}

const QString& PriorityInfo::id() const noexcept
{
    return m_id;
}

void PriorityInfo::setId(const QString& newId) noexcept
{
    m_id = newId;
}

bool PriorityInfo::admissionFlag() const noexcept
{
    return m_admissionFlag;
}

void PriorityInfo::setAdmissionFlag(bool newAdmissionsFlag) noexcept
{
    m_admissionFlag = newAdmissionsFlag;
}

bool PriorityInfo::isBVI() const noexcept
{
    return m_isBVI;
}

void PriorityInfo::setIsBVI(bool newIsBVI) noexcept
{
    m_isBVI = newIsBVI;
}

const QString& PriorityInfo::division() const noexcept
{
    return m_division;
}

void PriorityInfo::setDivision(const QString& newDivision) noexcept
{
    m_division = newDivision;
}

bool PriorityInfo::operator==(const PriorityInfo& copy) const noexcept
{
    return (
        (m_egeScore == copy.m_egeScore) and (m_egeAdditionalScore == copy.m_egeAdditionalScore)
        and (m_priorityNumber == copy.m_priorityNumber) and (m_code == copy.m_code) and (m_name == copy.m_name)
        and (m_studyForm == copy.m_studyForm) and (m_studyType == copy.m_studyType)
        and (m_subjectScores == copy.m_subjectScores) and (m_id == copy.m_id)
        and (m_admissionFlag == copy.m_admissionFlag) and (m_isBVI == copy.m_isBVI)
        and (m_division == copy.m_division));
}

bool PriorityInfo::operator!=(const PriorityInfo& copy) const noexcept
{
    return !(*this == copy);
}

bool PriorityInfo::operator<(const PriorityInfo& copy) const noexcept
{
    if (m_isBVI == false and copy.m_isBVI == true)
        return true;
    else if (m_isBVI == true and copy.m_isBVI == false)
        return false;

    if (m_egeScore < copy.m_egeScore)
        return true;
    else if (m_egeScore == copy.m_egeScore)
    {
        if (m_egeAdditionalScore > copy.m_egeAdditionalScore)
            return true;
        else
        {
            if (m_subjectScores.size() < 3 or copy.m_subjectScores.size() < 3)
            {
                qCritical() << "APPLICANTS DO NOT HAVE 3 SUBJECTS TO COMPARE";
                return m_id > copy.m_id;
            }

            if (m_egeAdditionalScore == copy.m_egeAdditionalScore)
            {
                if (m_subjectScores[0] < copy.m_subjectScores[0])


                    return true;
                else if (m_subjectScores[0] == copy.m_subjectScores[0])
                {
                    if (m_subjectScores[1] < copy.m_subjectScores[1])
                        return true;
                    else if (m_subjectScores[1] == copy.m_subjectScores[1])
                    {
                        if (m_subjectScores[2] < copy.m_subjectScores[2])
                            return true;
                        else if (m_subjectScores[2] == copy.m_subjectScores[2])
                        {
                            qDebug() << "WHYYYYYYYYY ???????????";
                            //TODO: Уведомить об этом событии пользователя
                            return m_id > copy.m_id;
                        }
                        else
                            return false;
                    }
                    else
                        return false;
                }
                else
                    return false;
            }
            else
                return false;
        }
    }
    else
        return false;
}

bool PriorityInfo::operator>(const PriorityInfo& copy) const noexcept
{
    return (!(*this < copy) and (*this != copy));
}

bool PriorityInfo::operator<=(const PriorityInfo& copy) const noexcept
{
    return !(*this > copy);
}

bool PriorityInfo::operator>=(const PriorityInfo& copy) const noexcept
{
    return !(*this < copy);
}

uint32_t PriorityInfo::egeScore() const noexcept
{
    return m_egeScore;
}

void PriorityInfo::setEgeScore(uint32_t newEgeScore) noexcept
{
    m_egeScore = newEgeScore;
}

#include "stats-page-model.h"

#include <algorithm>
#include <limits>
#include <utility>

#include <QHash>

StatsPageModel::StatsPageModel(QObject* parent)
    : QObject(parent)
    , m_applicantsListModel(std::make_shared<ApplicantsListModel>())
{}

void StatsPageModel::setFaculties(std::shared_ptr<QList<FacultyDirection>> data)
{
    m_facultiesList = std::move(data);
    rebuildDirectionStats();
    rebuildFacultyStats();
    gettingReadyPrevPage();
}

std::shared_ptr<ApplicantsListModel> StatsPageModel::getApplicantsListModel() const noexcept
{
    return m_applicantsListModel;
}

void StatsPageModel::clearLastChosenInfo() noexcept
{
    m_lastChosenCode.clear();
    m_lastChosenDirectionName.clear();
    m_lastChosenStudyType.clear();
    m_lastChosenStudyForm.clear();
    m_lastChosenFacultyName.clear();
}

void StatsPageModel::setLastChosenDirectionInfo(
    const QString& lastChosenCode,
    const QString& lastChosenDirectionName,
    const QString& lastChosenStudyType,
    const QString& lastChosenStudyForm)
{
    clearLastChosenInfo();

    m_lastChosenCode = lastChosenCode;
    m_lastChosenDirectionName = lastChosenDirectionName;
    m_lastChosenStudyType = lastChosenStudyType;
    m_lastChosenStudyForm = lastChosenStudyForm;
}

void StatsPageModel::setLastChosenFacultyInfo(const QString& lastChosenFacultyName)
{
    clearLastChosenInfo();
    m_lastChosenFacultyName = lastChosenFacultyName;
}

void StatsPageModel::rebuildDirectionStats()
{
    m_directionsStats.clear();
    if (!m_facultiesList)
        return;

    m_directionsStats.reserve(m_facultiesList->size());

    for (int i = 0; i < m_facultiesList->size(); ++i) {
        const FacultyDirection& dir = m_facultiesList->at(i);
        const auto& pool = dir.pool();

        DirectionStats d;
        d.name = dir.name();
        d.code = dir.code();
        d.facultyName = dir.division();
        d.form = dir.studyForm();
        d.type = dir.studyType();
        d.capacity = dir.capacity();
        d.size = pool.size();
        d.sourceIndex = i;

        if (!pool.isEmpty()) {
            int maxV = std::numeric_limits<int>::min();
            int minV = std::numeric_limits<int>::max();
            long long sum = 0;

            for (const auto& p : pool) {
                const int score = p.first.egeScore();
                maxV = std::max(maxV, score);
                minV = std::min(minV, score);
                sum += score;

                const int bucket = (score - StatsConfig::kMinScoreBucket) / StatsConfig::kBucketStep;
                if (bucket >= 0 and bucket < StatsConfig::kBucketCount)
                    ++d.scoreDistribution[bucket];
            }

            d.maxSumScore = maxV;
            d.minSumScore = minV;
            d.midSumScore = pool[pool.size() / 2].first.egeScore();
            d.meanSumScore = static_cast<double>(sum) / pool.size();
        }

        m_directionsStats.append(std::move(d));
    }
}

void StatsPageModel::rebuildFacultyStats()
{
    m_facultiesStats.clear();
    if (m_directionsStats.isEmpty())
        return;

    QHash<QString, int> facultyIndex;

    for (int i = 0; i < m_directionsStats.size(); ++i) {
        const DirectionStats& d = m_directionsStats[i];

        auto it = facultyIndex.find(d.facultyName);
        if (it == facultyIndex.end()) {
            FacultyStats f;
            f.facultyName = d.facultyName;
            m_facultiesStats.append(std::move(f));
            it = facultyIndex.insert(d.facultyName, m_facultiesStats.size() - 1);
        }

        FacultyStats& f = m_facultiesStats[*it];
        f.directionIndices.append(i);
        f.totalSize += d.size;
        f.totalCapacity += d.capacity;

        if (d.maxSumScore)
            f.maxSumScore = f.maxSumScore ? std::max(*f.maxSumScore, *d.maxSumScore) : d.maxSumScore;
        if (d.minSumScore)
            f.minSumScore = f.minSumScore ? std::min(*f.minSumScore, *d.minSumScore) : d.minSumScore;
    }

    for (auto& f : m_facultiesStats) {
        double weightedSum = 0.0;
        int total = 0;
        for (int idx : std::as_const(f.directionIndices)) {
            const auto& d = m_directionsStats[idx];
            if (d.meanSumScore) {
                weightedSum += *d.meanSumScore * d.size;
                total += d.size;
            }
        }
        if (total > 0)
            f.meanSumScore = weightedSum / total;
    }
}

void StatsPageModel::gettingReadyPrevPage()
{
    if (!m_lastChosenFacultyName.isEmpty()) {
        emit loadFacultyPage(m_lastChosenFacultyName);
        return;
    }

    if (m_lastChosenCode.isEmpty() or m_lastChosenDirectionName.isEmpty() or m_lastChosenStudyType.isEmpty()
        or m_lastChosenStudyForm.isEmpty()) {
        emit nothingToLoad();
        return;
    }

    StudyForm form = StudyForm::Error;
    StudyType type = StudyType::Error;

    // Сначала проверяем "Очно-заочн", чтобы не сработало ложное совпадение по подстроке "Очн"
    if (m_lastChosenStudyForm.contains(QStringLiteral("Очно-заочн"))) {
        form = StudyForm::PersonalNotPersonal;
    } else if (m_lastChosenStudyForm.contains(QStringLiteral("Очн"))) {
        form = StudyForm::Personal;
    } else if (m_lastChosenStudyForm.contains(QStringLiteral("Заочн"))) {
        form = StudyForm::NotPersonal;
    }

    if (m_lastChosenStudyType.contains(QStringLiteral("Бюджет"))) {
        type = StudyType::Budget;
    } else if (m_lastChosenStudyType.contains(QStringLiteral("Отдельн"))) {
        type = StudyType::Kvot;
    } else if (m_lastChosenStudyType.contains(QStringLiteral("Особ"))) {
        type = StudyType::SpecialRight;
    } else if (m_lastChosenStudyType.contains(QStringLiteral("Внебюджет"))) {
        type = StudyType::NonBudget;
    } else if (m_lastChosenStudyType.contains(QStringLiteral("Целев"))) {
        type = StudyType::CompanySponsor;
    }

    for (int i = 0; i < m_directionsStats.size(); ++i) {
        const auto& d = m_directionsStats[i];
        if (d.name == m_lastChosenDirectionName and d.code == m_lastChosenCode and d.type == type and d.form == form) {
            emit loadDirectionPage(i);
            return;
        }
    }

    emit nothingToLoad();
}

QVariantMap StatsPageModel::directionStatsAt(int index) const
{
    if (index < 0 or index >= m_directionsStats.size())
        return {};

    const auto& d = m_directionsStats[index];

    if (m_facultiesList and d.sourceIndex >= 0 and d.sourceIndex < m_facultiesList->size()) {
        m_applicantsListModel->setApplicantsList((*m_facultiesList)[d.sourceIndex].pool());
    }

    QVariantMap m;
    m[QStringLiteral("name")] = d.name;
    m[QStringLiteral("code")] = d.code;
    m[QStringLiteral("facultyName")] = d.facultyName;
    m[QStringLiteral("size")] = d.size;
    m[QStringLiteral("capacity")] = d.capacity;
    if (d.maxSumScore)
        m[QStringLiteral("maxScore")] = *d.maxSumScore;
    if (d.minSumScore)
        m[QStringLiteral("minScore")] = *d.minSumScore;
    if (d.meanSumScore)
        m[QStringLiteral("meanScore")] = *d.meanSumScore;
    if (d.midSumScore)
        m[QStringLiteral("midScore")] = *d.midSumScore;

    switch (d.form) {
    case StudyForm::Personal:
        m[QStringLiteral("studyForm")] = QStringLiteral("Очная");
        break;
    case StudyForm::NotPersonal:
        m[QStringLiteral("studyForm")] = QStringLiteral("Заочная");
        break;
    case StudyForm::PersonalNotPersonal:
        m[QStringLiteral("studyForm")] = QStringLiteral("Очно-заочная");
        break;
    case StudyForm::Error:
        m[QStringLiteral("studyForm")] = QStringLiteral("ОШИБКА ФОРМЫ ОБУЧЕНИЯ");
        break;
    }

    switch (d.type) {
    case StudyType::Budget:
        m[QStringLiteral("studyType")] = QStringLiteral("Бюджет");
        break;
    case StudyType::CompanySponsor:
        m[QStringLiteral("studyType")] = QStringLiteral("Целевое");
        break;
    case StudyType::Kvot:
        m[QStringLiteral("studyType")] = QStringLiteral("Отдельная квота");
        break;
    case StudyType::SpecialRight:
        m[QStringLiteral("studyType")] = QStringLiteral("Особое право");
        break;
    case StudyType::NonBudget:
        m[QStringLiteral("studyType")] = QStringLiteral("ОШИБКА ТИПА ОБУЧЕНИЯ (ЗДЕСЬ ПЛАТНОГО БЫТЬ НЕ ДОЛЖНО)");
        break;
    case StudyType::Error:
        m[QStringLiteral("studyType")] = QStringLiteral("ОШИБКА ТИПА ОБУЧЕНИЯ");
        break;
    }

    QVariantList dist;
    dist.reserve(d.scoreDistribution.size());
    for (int v : d.scoreDistribution)
        dist.append(v);

    m[QStringLiteral("scoreDistribution")] = dist;
    m[QStringLiteral("scoreBucketStart")] = StatsConfig::kMinScoreBucket;
    m[QStringLiteral("scoreBucketStep")] = StatsConfig::kBucketStep;
    return m;
}

QVariantMap StatsPageModel::facultyStats(const QString& name) const
{
    for (const auto& f : m_facultiesStats) {
        if (f.facultyName != name)
            continue;

        QVariantMap m;
        m[QStringLiteral("facultyName")] = f.facultyName;
        m[QStringLiteral("totalSize")] = f.totalSize;
        m[QStringLiteral("totalCapacity")] = f.totalCapacity;
        m[QStringLiteral("directionCount")] = f.directionIndices.size();
        if (f.maxSumScore)
            m[QStringLiteral("maxScore")] = *f.maxSumScore;
        if (f.minSumScore)
            m[QStringLiteral("minScore")] = *f.minSumScore;
        if (f.meanSumScore)
            m[QStringLiteral("meanScore")] = *f.meanSumScore;
        return m;
    }

    return {};
}

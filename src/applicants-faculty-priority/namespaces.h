#ifndef NAMESPACES_H
#define NAMESPACES_H

enum class ApplicantsFilterFlags {
    All = 0,
    AdmissionsTrue,
    AdmissionsFalse,
    Error,
    Uninitialized,
};

enum class StudyType {
    NonBudget = 0,
    Budget,
    SpecialRight,
    Kvot,
    CompanySponsor,
    NoOne,
    Error,
    Uninitialized,
};

enum class StudyForm {
    Personal = 0,
    PersonalNotPersonal,
    NotPersonal,
    Error,
    Uninitialized,
};

#endif // NAMESPACES_H

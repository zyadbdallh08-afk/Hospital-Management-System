#pragma once
#include <string>

struct Patient {
    int id{};
    std::string nationalID;
    std::string name;
    int age{};
    std::string gender;
};

struct Doctor {
    int id{};
    std::string name;
    std::string specialization;
};

struct VisitRecord {
    int patientID{};
    int doctorID{};
    std::string date;
    std::string diagnosis;
    std::string treatment;
};

enum class Severity { Normal = 1, Critical = 2 };

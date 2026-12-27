// Neval Yılmaz | Tarih: 26.12.2026
#ifndef ENROLLMENT_H
#define ENROLLMENT_H
#include <string>
#include <vector>

class Student;
class Assessment;
class Course;

class Enrollment {
private:
    Student* student;
    std::vector<double> scores;
    double average;
    std::string letterGrade;

    friend class Course;
    void appendScore();

public:
    Enrollment(Student* student, std::vector<double>::size_type assessmentCount);
    ~Enrollment() = default;

    Student* getStudent() const;
    const std::vector<double>& getScores() const;
    double getAverage() const;
    const std::string& getLetterGrade() const;

    void setScore(int index, double score);
    double calculateAverage(const std::vector<Assessment*>& assessments);
    void setLetterGrade(const std::string& g);
};

#endif

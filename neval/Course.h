// Neval Yılmaz | Tarih: 26.12.2026
#ifndef COURSE_H
#define COURSE_H
#include "CourseStatus.h"
#include "Enrollment.h"
#include <string>
#include <vector>

class Student;
class Instructor;
class Assessment;
class GradingPolicy;
class Department;

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    std::vector<Assessment*> assessments;
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;
    Department* department;
    friend class Department;
    void enrollInternal(Student* s);

    Enrollment& findEnrollment(int studentID);
    void requireStatus(CourseStatus required) const;

public:
    Course(int courseID, const std::string& name, int credits, int capacity,
           Instructor* instructor, GradingPolicy* policy);
    ~Course();
    
    // Course nesnesinin kopayalanmasini engeller.
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    int getID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    int getEnrollmentCount() const;
    CourseStatus getStatus() const;
    std::string getStatusName() const;
    Instructor* getInstructor() const;
    GradingPolicy* getPolicy() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    bool isEnrolled(int studentID) const;

    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();
    void printGradeList() const;
    void printProperties() const;
};

#endif

// Neval Yılmaz | Tarih: 26.12.2026
#ifndef DEPARTMENT_H
#define DEPARTMENT_H
#include <string>
#include <vector>

class User;
class Student;
class Course;

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

    bool hasUser(const User* u) const;

public:
    Department(const std::string& name);
    ~Department();

    // Bölüm, User ve Course nesnelerinin sahibidir.
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    const std::string& getName() const;
    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;

    void addUser(User* u);
    void addCourse(Course* c);
    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    void enroll(Student* s, int courseID);
    void drop(int studentID, int courseID);
    int totalCredits(int studentID) const;
    void listCourses() const;
};

#endif

//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#ifndef USER_H
#define USER_H
#include <string>

class Department; 

class User {
    private:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:
    User(int userID, const std::string& name, const std::string& username,
         const std::string& password);
    virtual ~User() {}
    int getID() const;
    const std::string& getName() const;
    const std::string& getUsername() const;
    bool checkAccount(const std::string& user, const std::string& pass) const;

    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;


};
#endif

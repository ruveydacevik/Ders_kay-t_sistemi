//Ogrenci: Ruveyda Cevik
//Tarih: 25.12.2026

#include "User.h"
#include <iostream>

User::User(int userID, const std::string& name,
           const std::string& username, const std::string& password)
    : userID(userID), name(name), username(username), password(password) {}

User::~User(){}

int User::getID() const {
    return userID;
}

const std::string& User::getName() const {
    return name;
}

const std::string& User::getUsername() const {
    return username;
}

bool User::checkAccount(const std::string& user, const std::string& pass) const {
    //kullanici adi ve sifre birebir birlesiyorsa sifre gecerli.
    return username == user && password == pass;
}

void User::printProperties() const {
    // Kullanicinin temel bilgilerini basar; getRole() alt sinifa gore calisir (polimorfizm)
    std::cout << "Kullanici ID: " << userID << '\n'
              << "Ad Soyad: " << name << '\n'
              << "Rol: " << getRole() << '\n';
}
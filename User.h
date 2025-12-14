#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <ctime>
#include <iostream>
#include <cstdio> 

struct User {
    std::string first_name, last_name, dob, temp_address, perm_address, 
                gender, father_first_name, father_last_name, mother_first_name, 
                mother_last_name, user_id, password, citizenship_type, status;

    void write(std::ostream& os) const {
        os << first_name << " " << last_name << " " << dob << " "
           << temp_address << " " << perm_address << " " << gender << " "
           << father_first_name << " " << father_last_name << " "
           << mother_first_name << " " << mother_last_name << " "
           << user_id << " " << password << " "
           << citizenship_type << " " << status << std::endl;
    }
};

struct Admin {
    std::string name, dob, education_level, user_id, password, mobile_number;
    
    void write(std::ostream& os) const {
        os << name << "|" << dob << "|" << education_level << "|" 
           << user_id << " " << password << " " << mobile_number << std::endl;
    }
};


inline User currentUser; 
inline Admin currentAdmin;


inline bool read_user_record(std::istream& is, User& user) {
    is >> user.first_name >> user.last_name >> user.dob
       >> user.temp_address >> user.perm_address >> user.gender
       >> user.father_first_name >> user.father_last_name
       >> user.mother_first_name >> user.mother_last_name
       >> user.user_id >> user.password >> user.citizenship_type
       >> user.status;
    
    return is.good() || (!is.eof() && !is.fail());
}

inline bool read_admin_record(std::istream& is, Admin& admin) {
    if (!std::getline(is, admin.name, '|')) return false;
    if (!std::getline(is, admin.dob, '|')) return false;
    if (!std::getline(is, admin.education_level, '|')) return false;
    if (!(is >> admin.user_id >> admin.password >> admin.mobile_number)) return false;
    return is.good() || (!is.eof() && !is.fail());
}
inline int validate_age(const std::string& dob) {
    int day = 0, month = 0, year = 0;
    if (sscanf(dob.c_str(), "%d-%d-%d", &day, &month, &year) != 3) {
        return 0; 
    }
    std::time_t t = std::time(nullptr);
    std::tm* tm = std::localtime(&t);
    int current_year = tm->tm_year + 1900;
    int current_month = tm->tm_mon + 1;
    int current_day = tm->tm_mday;
    int age = current_year - year;
    if (current_month < month || (current_month == month && current_day < day)) {
        age--;
    }
    return (age >= 16);
}

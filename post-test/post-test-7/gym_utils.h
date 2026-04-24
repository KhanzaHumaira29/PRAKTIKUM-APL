#ifndef GYM_UTILS_H
#define GYM_UTILS_H

#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

struct Akun {
    string username;
    string password;
};

struct Membership {
    string jenisMembership;
    int durasiBulan;
};

struct MemberGym {
    int idMember;
    string namaMember;
    int umurMember;
    Membership informasiMembership;
};

void clearScreen() {
    system("cls");
}

void pause() {
    cout << "\nTekan Enter untuk lanjut...";
    cin.ignore(10000, '\n');
    cin.get();
}

#endif
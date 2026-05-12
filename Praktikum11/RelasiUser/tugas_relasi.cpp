#include <iostream>
#include <vector>
#include <string>
using namespace std;

class user {
protected:
    static int globalId;
    int id;
    string nama;
    string email;

public:
    user(string pNama, string pEmail) {
        nama = pNama;
        email = pEmail;
        id = generateId();
    }

    static int generateId() {
        return ++globalId;
    }
};

int user::globalId = 0;

class member : public user {
private:
    bool status;

public:
    member(string pNama, string pEmail)
        : user(pNama, pEmail) {
        status = true;
    }

    void setStatus(bool pStatus) {
        status = pStatus;
    }

    bool getStatus() {
        return status;
    }

    void showProfile() {
        cout << "ID     : " << id << endl;
        cout << "Nama   : " << nama << endl;
        cout << "Email  : " << email << endl;
        cout << "Status : " << (status ? "Aktif" : "Nonaktif") << endl;
        cout << endl;
    }
};

class admin : public user {
private:
    vector<member*> daftarMember;

public:
    admin(string pNama, string pEmail)
        : user(pNama, pEmail) {}

    void tambahMember(member* m) {
        daftarMember.push_back(m);
    }

    void showAllMember() {
        cout << "=== DAFTAR MEMBER ===" << endl;

        for (auto m : daftarMember) {
            m->showProfile();
        }
    }

    void toggleActivationMember(member* m) {
        m->setStatus(!m->getStatus());
    }
};

int main() {
    admin admin1("Admin UMY", "admin@umy.ac.id");

    member m1("Rifky", "rifky@gmail.com");
    member m2("Budi", "budi@gmail.com");

    admin1.tambahMember(&m1);
    admin1.tambahMember(&m2);

    admin1.showAllMember();

    admin1.toggleActivationMember(&m2);

    cout << "Setelah toggle status:\n" << endl;

    admin1.showAllMember();

    return 0;
}
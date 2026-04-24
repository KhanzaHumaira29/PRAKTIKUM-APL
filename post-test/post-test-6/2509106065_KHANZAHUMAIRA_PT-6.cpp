#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <stdexcept> // Library eksternal untuk Exception Handling
#include "gym_utils.h" // User-Defined Library

using namespace std;

// Semua fungsi diletakkan utuh sebelum main() agar tidak perlu prototipe.
// Urutan fungsi diatur agar fungsi yang memanggil fungsi lain berada di bawahnya.

int hitungMemberRekursif(int jumlahMember) {
    if (jumlahMember == 0) return 0;
    return 1 + hitungMemberRekursif(jumlahMember - 1);
}

void bubbleSortNama(MemberGym arr[], int jumlahData) {
    for (int i = 0; i < jumlahData - 1; i++) {
        for (int j = 0; j < jumlahData - i - 1; j++) {
            if (arr[j].namaMember > arr[j + 1].namaMember) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void selectionSortUmur(MemberGym arr[], int jumlahData) {
    for (int i = 0; i < jumlahData - 1; i++) {
        int indexMaksimum = i;
        for (int j = i + 1; j < jumlahData; j++) {
            if (arr[j].umurMember > arr[indexMaksimum].umurMember) {
                indexMaksimum = j;
            }
        }
        swap(arr[i], arr[indexMaksimum]);
    }
}

void insertionSortDurasi(MemberGym arr[], int jumlahData) {
    for (int i = 1; i < jumlahData; i++) {
        MemberGym dataSementara = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].informasiMembership.durasiBulan > dataSementara.informasiMembership.durasiBulan) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = dataSementara;
    }
}

void searchIDLinear(MemberGym daftarMember[], int jumlahMember, int idDicari) {
    bool ditemukan = false;
    for (int i = 0; i < jumlahMember; i++) {
        if (daftarMember[i].idMember == idDicari) {
            ditemukan = true;
            cout << "\n[ Data Member Ditemukan ]\n";
            cout << "ID Member  : " << daftarMember[i].idMember << endl;
            cout << "Nama       : " << daftarMember[i].namaMember << endl;
            cout << "Umur       : " << daftarMember[i].umurMember << endl;
            cout << "Membership : " << daftarMember[i].informasiMembership.jenisMembership << endl;
            break;
        }
    }
    if (!ditemukan) cout << "\nID " << idDicari << " tidak ditemukan.\n";
}

void searchNamaBinary(MemberGym daftarMember[], int jumlahMember, string namaDicari) {
    bubbleSortNama(daftarMember, jumlahMember);

    int batasBawah = 0, batasAtas = jumlahMember - 1;
    bool ditemukan = false;

    while (batasBawah <= batasAtas) {
        int nilaiTengah = batasBawah + (batasAtas - batasBawah) / 2;
        if (daftarMember[nilaiTengah].namaMember == namaDicari) {
            ditemukan = true;
            cout << "\n[ Data Member Ditemukan ]\n";
            cout << "ID Member  : " << daftarMember[nilaiTengah].idMember << endl;
            cout << "Nama       : " << daftarMember[nilaiTengah].namaMember << endl;
            cout << "Umur       : " << daftarMember[nilaiTengah].umurMember << endl;
            cout << "Membership : " << daftarMember[nilaiTengah].informasiMembership.jenisMembership << endl;
            break;
        }
        if (daftarMember[nilaiTengah].namaMember < namaDicari) batasBawah = nilaiTengah + 1;
        else batasAtas = nilaiTengah - 1;
    }
    if (!ditemukan) cout << "\nNama '" << namaDicari << "' tidak ditemukan.\n";
}

void tambahMember(MemberGym daftarMember[], int *jumlahMember, int *autoID) {
    if (*jumlahMember >= 100) {
        cout << "Data member sudah penuh.\n";
        return;
    }

    cout << "\n-------- TAMBAH MEMBER --------\n";
    daftarMember[*jumlahMember].idMember = (*autoID)++;

    cout << "Nama Member : ";
    cin >> daftarMember[*jumlahMember].namaMember;

    // Limitasi kompleks menggunakan try, throw, catch
    bool umurValid = false;
    while (!umurValid) {
        try {
            int inputUmur;
            cout << "Umur Member (12 - 80 tahun): ";
            cin >> inputUmur;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw invalid_argument("Umur harus berupa ANGKA!");
            }
            if (inputUmur < 12 || inputUmur > 80) {
                throw out_of_range("Batas umur pendaftaran adalah 12 hingga 80 tahun.");
            }

            daftarMember[*jumlahMember].umurMember = inputUmur;
            umurValid = true;
        } catch (const exception& error) {
            cout << "[Kesalahan] " << error.what() << "\n\n";
        }
    }

    bool jenisValid = false;
    while (!jenisValid) {
        try {
            int pilihanMembership;
            cout << "\nPilih Jenis Membership\n";
            cout << "1. Reguler\n2. Ultra\n3. Premium\nPilihan : ";
            cin >> pilihanMembership;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw invalid_argument("Pilihan harus berupa ANGKA!");
            }
            if (pilihanMembership < 1 || pilihanMembership > 3) {
                throw out_of_range("Pilihan jenis membership hanya 1, 2, atau 3.");
            }

            if (pilihanMembership == 1) {
                daftarMember[*jumlahMember].informasiMembership = {"Reguler", 1};
            } else if (pilihanMembership == 2) {
                daftarMember[*jumlahMember].informasiMembership = {"Ultra", 6};
            } else {
                daftarMember[*jumlahMember].informasiMembership = {"Premium", 24};
            }
            jenisValid = true;

        } catch (const exception& error) {
            cout << "[Kesalahan] " << error.what() << "\n";
        }
    }

    (*jumlahMember)++;
    cout << "Member berhasil ditambahkan.\n";
}

void lihatMember(MemberGym daftarMember[], int jumlahMember) {
    if (jumlahMember == 0) {
        cout << "Data masih kosong.\n";
        return;
    }

    cout << "\n+----+---------------+------+-------------+--------+\n";
    cout << "| ID | Nama          | Umur | Membership  | Durasi |\n";
    cout << "+----+---------------+------+-------------+--------+\n";

    for (int i = 0; i < jumlahMember; i++) {
        cout << "| " << setw(2) << daftarMember[i].idMember << " | "
             << setw(13) << left << daftarMember[i].namaMember << " | "
             << setw(4) << right << daftarMember[i].umurMember << " | "
             << setw(11) << left << daftarMember[i].informasiMembership.jenisMembership << " | "
             << setw(6) << right << daftarMember[i].informasiMembership.durasiBulan << " |\n";
    }

    cout << "+----+---------------+------+-------------+--------+\n";
    cout << "Total Member: " << hitungMemberRekursif(jumlahMember) << endl;
}

void updateMember(MemberGym daftarMember[], int jumlahMember) {
    if (jumlahMember == 0) {
        cout << "Data member kosong, tidak ada yang bisa diupdate.\n";
        return;
    }

    int idDicari;
    bool ditemukan = false;
    cout << "Masukkan ID Member: ";
    cin >> idDicari;

    for (int i = 0; i < jumlahMember; i++) {
        if (daftarMember[i].idMember == idDicari) {
            ditemukan = true;
            cout << "Nama Baru: ";
            cin >> daftarMember[i].namaMember;

            bool umurValid = false;
            while (!umurValid) {
                try {
                    int inputUmur;
                    cout << "Umur Baru (12 - 80 tahun): ";
                    cin >> inputUmur;
                    
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        throw invalid_argument("Input umur tidak valid!");
                    }
                    if (inputUmur < 12 || inputUmur > 80) {
                        throw out_of_range("Umur di luar batas yang ditentukan.");
                    }
                    
                    daftarMember[i].umurMember = inputUmur;
                    umurValid = true;
                } catch (const exception& error) {
                    cout << "[Kesalahan] " << error.what() << endl;
                }
            }

            bool jenisValid = false;
            while (!jenisValid) {
                try {
                    int pilihanBaru;
                    cout << "\n1. Reguler\n2. Ultra\n3. Premium\nPilihan Baru : ";
                    cin >> pilihanBaru;
                    
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        throw invalid_argument("Pilihan harus berupa angka!");
                    }
                    if (pilihanBaru < 1 || pilihanBaru > 3) {
                        throw out_of_range("Pilihan harus 1, 2, atau 3.");
                    }

                    if (pilihanBaru == 1) daftarMember[i].informasiMembership = {"Reguler", 1};
                    else if (pilihanBaru == 2) daftarMember[i].informasiMembership = {"Ultra", 6};
                    else daftarMember[i].informasiMembership = {"Premium", 24};
                    jenisValid = true;
                } catch (const exception& error) {
                    cout << "[Kesalahan] " << error.what() << endl;
                }
            }
            cout << "Data berhasil diupdate.\n";
            return;
        }
    }
    if (!ditemukan) cout << "ID tidak ditemukan.\n";
}

void hapusMember(MemberGym daftarMember[], int *jumlahMember) {
    if (*jumlahMember == 0) {
        cout << "Data member kosong, tidak ada yang bisa dihapus.\n";
        return;
    }

    int idDihapus;
    cout << "Masukkan ID yang ingin dihapus: ";
    cin >> idDihapus;

    for (int i = 0; i < *jumlahMember; i++) {
        if (daftarMember[i].idMember == idDihapus) {
            for (int j = i; j < *jumlahMember - 1; j++) {
                daftarMember[j] = daftarMember[j + 1];
            }
            (*jumlahMember)--;
            cout << "Member berhasil dihapus.\n";
            return;
        }
    }
    cout << "ID tidak ditemukan.\n";
}

void menuUtama(MemberGym daftarMember[], int *jumlahMember, int *autoID) {
    int pilihanMenu;

    do {
        clearScreen();
        cout << "====================================\n";
        cout << "  MENU UTAMA MANAJEMEN MEMBER GYM   \n";
        cout << "====================================\n";
        cout << "[1] Tambah Member                   \n";
        cout << "[2] Lihat Member                    \n";
        cout << "[3] Update Member                   \n";
        cout << "[4] Hapus Member                    \n";
        cout << "[5] Urutkan Member                  \n";
        cout << "[6] Cari Member                     \n";
        cout << "[7] Logout                          \n";
        cout << "====================================\n";
        cout << "Jumlah Member saat ini: " << *jumlahMember << endl;

        try {
            cout << "Pilih: ";
            cin >> pilihanMenu;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw invalid_argument("Mohon masukkan angka, bukan huruf/karakter.");
            }

            switch (pilihanMenu) {
                case 1:
                    clearScreen();
                    tambahMember(daftarMember, jumlahMember, autoID);
                    pause();
                    break;
                case 2:
                    clearScreen();
                    lihatMember(daftarMember, *jumlahMember);
                    pause();
                    break;
                case 3:
                    clearScreen();
                    updateMember(daftarMember, *jumlahMember);
                    pause();
                    break;
                case 4:
                    clearScreen();
                    hapusMember(daftarMember, jumlahMember);
                    pause();
                    break;
                case 5: {
                    clearScreen();
                    if (*jumlahMember == 0) {
                        cout << "Data kosong, tidak ada yang bisa diurutkan.\n";
                        pause();
                        break;
                    }
                    int pilihanUrut;
                    cout << "=== URUTKAN MEMBER ===\n";
                    cout << "1. Nama (A-Z)\n2. Umur (Tertua-Termuda)\n3. Durasi (Terbaru-Terlama)\nPilih: ";
                    cin >> pilihanUrut;

                    if (pilihanUrut == 1) {
                        bubbleSortNama(daftarMember, *jumlahMember);
                        cout << "Nama berhasil diurutkan.\n";
                    } else if (pilihanUrut == 2) {
                        selectionSortUmur(daftarMember, *jumlahMember);
                        cout << "Umur berhasil diurutkan.\n";
                    } else if (pilihanUrut == 3) {
                        insertionSortDurasi(daftarMember, *jumlahMember);
                        cout << "Durasi berhasil diurutkan.\n";
                    } else {
                        cout << "Pilihan tidak valid.\n";
                    }
                    pause();
                    break;
                }
                case 6: {
                    clearScreen();
                    if (*jumlahMember == 0) {
                        cout << "Data kosong, tidak ada yang bisa dicari.\n";
                        pause();
                        break;
                    }
                    int pilihanCari;
                    cout << "=== CARI MEMBER ===\n";
                    cout << "1. Berdasarkan ID\n2. Berdasarkan Nama\nPilih: ";
                    cin >> pilihanCari;

                    if (pilihanCari == 1) {
                        int idCari;
                        cout << "Masukkan ID: ";
                        cin >> idCari;
                        searchIDLinear(daftarMember, *jumlahMember, idCari);
                    } else if (pilihanCari == 2) {
                        string namaCari;
                        cout << "Masukkan Nama: ";
                        cin >> namaCari;
                        searchNamaBinary(daftarMember, *jumlahMember, namaCari);
                    } else {
                        cout << "Pilihan tidak valid.\n";
                    }
                    pause();
                    break;
                }
                case 7:
                    cout << "Proses logout...\n";
                    break;
                default:
                    throw out_of_range("Menu tidak tersedia. Silakan pilih 1-7.");
            }
        } catch (const exception& error) {
            cout << "\n[Peringatan] " << error.what() << endl;
            pause();
        }

    } while (pilihanMenu != 7);
}

bool loginUser(Akun akunSistem) {
    string inputUsername, inputPassword;
    int kesempatan = 0;

    while (kesempatan < 3) {
        clearScreen();
        cout << "-------- LOGIN SISTEM --------\n";
        cout << "Username: ";
        cin >> inputUsername;
        cout << "Password: ";
        cin >> inputPassword;

        if (inputUsername == akunSistem.username && inputPassword == akunSistem.password) {
            cout << "\nLogin berhasil!\n";
            pause();
            return true;
        }

        kesempatan++;
        cout << "Gagal login! Percobaan sisa: " << 3 - kesempatan << endl;
        pause();
    }

    cout << "\nAnda telah gagal login 3 kali.\n";
    pause();
    return false;
}

int main() {
    Akun akunSistem = {"Khanza", "065"};
    MemberGym daftarMember[100];

    int totalMember = 0;
    int idBerjalan = 1;
    int menuMasuk;

    do {
        clearScreen();
        cout << "====================================\n";
        cout << "   SISTEM MANAJEMEN MEMBER GYM      \n";
        cout << "====================================\n";
        cout << "[1] Login                           \n";
        cout << "[2] Keluar                          \n";
        cout << "====================================\n";
        
        try {
            cout << "Pilih menu: ";
            cin >> menuMasuk;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw invalid_argument("Tipe input salah! Harus berupa angka.");
            }

            switch (menuMasuk) {
                case 1:
                    if (loginUser(akunSistem)) {
                        menuUtama(daftarMember, &totalMember, &idBerjalan);
                    }
                    break;
                case 2:
                    cout << "\nTelah keluar dari sistem manajemen.\n";
                    break;
                default:
                    throw out_of_range("Pilihan harus 1 atau 2.");
            }
        } catch (const exception& error) {
            cout << "\n[Peringatan] " << error.what() << endl;
            pause();
        }

    } while (menuMasuk != 2);

    return 0;
}
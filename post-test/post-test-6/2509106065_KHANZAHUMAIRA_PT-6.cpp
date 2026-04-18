#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cstdlib>
using namespace std;

void clearScreen()
{
    system("cls");
}

void pause()
{
    cout << "\nTekan Enter untuk lanjut...";
    cin.ignore();
    cin.get();
}

struct Akun
{
    string username;
    string password;
};

struct Membership
{
    string jenisMembership;
    int durasiBulan;
};

struct MemberGym
{
    int idMember;
    string namaMember;
    int umurMember;
    Membership informasiMembership;
};

bool loginUser(Akun akunUser);

void menuUtama(MemberGym daftarMember[], int *jumlahMember, int *autoID);

void tambahMember(MemberGym daftarMember[], int *jumlahMember, int *autoID);
void lihatMember(MemberGym daftarMember[], int jumlahMember);
void updateMember(MemberGym daftarMember[], int jumlahMember);
void hapusMember(MemberGym daftarMember[], int *jumlahMember);

int hitungMemberRekursif(int jumlahMember);

void bubbleSortNama(MemberGym daftarMember[], int jumlahMember);
void selectionSortUmur(MemberGym daftarMember[], int jumlahMember);
void insertionSortDurasi(MemberGym daftarMember[], int jumlahMember);

void searchIDLinear(MemberGym *daftarMember, int *jumlahMember, int *idDicari);
void searchNamaBinary(MemberGym *daftarMember, int *jumlahMember, string *namaDicari);

int main()
{
    Akun akunUser = {"Khanza", "065"};
    MemberGym daftarMember[100];

    int jumlahMember = 0;
    int autoID = 1;
    int menuAwal;

    do
    {
        clearScreen();

        cout << "====================================\n";
        cout << "   SISTEM MANAJEMEN MEMBER GYM      \n";
        cout << "====================================\n";
        cout << "[1] Login                           \n";
        cout << "[2] Keluar                          \n";
        cout << "====================================\n";
        cout << "Pilih menu: ";
        cin >> menuAwal;

        switch (menuAwal)
        {
            case 1:
                if (loginUser(akunUser))
                {
                    menuUtama(daftarMember, &jumlahMember, &autoID);
                }
                break;

            case 2:
                cout << "\nTelah keluar dari sistem manajemen member GYM.\n";
                break;

            default:
                cout << "Menu tidak tersedia.\n";
                pause();
        }

    } while (menuAwal != 2);

    return 0;
}

bool loginUser(Akun akunUser)
{
    string user, pass;
    int coba = 0;

    while (coba < 3)
    {
        clearScreen();
        cout << "-------- LOGIN --------\n";

        cout << "Username: ";
        cin >> user;
        cout << "Password: ";
        cin >> pass;

        if (user == akunUser.username && pass == akunUser.password)
        {
            cout << "\nLogin berhasil!\n";
            pause();
            return true;
        }

        coba++;
        cout << "Gagal login! Percobaan sisa: " << 3 - coba << endl;
        pause();
    }

    cout << "\nAnda telah gagal login 3 kali.\n";
    pause();
    return false;
}

void menuUtama(MemberGym daftarMember[], int *jumlahMember, int *autoID)
{
    int menu;

    do
    {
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
        cout << "Jumlah Member: " << *jumlahMember << endl;

        cout << "Pilih: ";
        cin >> menu;

        switch (menu)
        {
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

            case 5:
            {
                clearScreen();
                if (*jumlahMember == 0)
                {
                    cout << "Data member kosong, tidak ada yang bisa diurutkan.\n";
                    pause();
                    break;
                }

                int pilih;
                cout << "================================================\n";
                cout << "            SORTING DATA MEMBER GYM             \n";
                cout << "================================================\n";
                cout << "[1] Nama Member (A-Z)                           \n";
                cout << "[2] Umur Member (Tertua - Termuda)              \n";
                cout << "[3] Durasi Membership (Terbaru - Terlama)       \n";
                cout << "================================================\n";

                cout << "Pilih: ";
                cin >> pilih;

                if (pilih == 1)
                {
                    bubbleSortNama(daftarMember, *jumlahMember);
                    cout << "Nama berhasil diurutkan (ASC).\n";
                }
                else if (pilih == 2)
                {
                    selectionSortUmur(daftarMember, *jumlahMember);
                    cout << "Umur berhasil diurutkan (DESC).\n";
                }
                else if (pilih == 3)
                {
                    insertionSortDurasi(daftarMember, *jumlahMember);
                    cout << "Durasi membership berhasil diurutkan (ASC).\n";
                }
                else
                {
                    cout << "Pilihan tidak valid\n";
                }

                pause();
                break;
            }

            case 6:
            {
                clearScreen();
                if (*jumlahMember == 0)
                {
                    cout << "Data member kosong, tidak ada yang bisa dicari.\n";
                    pause();
                    break;
                }

                int pilihCari;
                cout << "====================================\n";
                cout << "          CARI DATA MEMBER          \n";
                cout << "====================================\n";
                cout << "[1] Cari berdasarkan ID             \n";
                cout << "[2] Cari berdasarkan Nama           \n";
                cout << "====================================\n";
                cout << "Pilih: ";
                cin >> pilihCari;

                if (pilihCari == 1)
                {
                    int idCari;
                    cout << "Masukkan ID member yang ingin dicari: ";
                    cin >> idCari;
                    searchIDLinear(daftarMember, jumlahMember, &idCari);
                }
                else if (pilihCari == 2)
                {
                    string namaCari;
                    cout << "Masukkan nama member yang dicari: ";
                    cin >> namaCari;
                    searchNamaBinary(daftarMember, jumlahMember, &namaCari);
                }
                else
                {
                    cout << "Pilihan tidak valid.\n";
                }

                pause();
                break;
            }

            case 7:
                cout << "Logout...\n";
                break;

            default:
                cout << "Menu tidak tersedia\n";
                pause();
        }

    } while (menu != 7);
}

void tambahMember(MemberGym daftarMember[], int *jumlahMember, int *autoID)
{
    if (*jumlahMember >= 100)
    {
        cout << "Data member sudah penuh.\n";
        return;
    }

    cout << "\n-------- TAMBAH MEMBER --------\n";
    daftarMember[*jumlahMember].idMember = (*autoID)++;

    cout << "Nama Member : ";
    cin >> daftarMember[*jumlahMember].namaMember;

    do
    {
        cout << "Umur Member : ";
        cin >> daftarMember[*jumlahMember].umurMember;
        if (daftarMember[*jumlahMember].umurMember < 0)
            cout << "Umur tidak boleh negatif.\n";
    } while (daftarMember[*jumlahMember].umurMember < 0);

    int pilihanMembership;
    do
    {
        cout << "\nPilih Jenis Membership\n";
        cout << "1. Reguler\n2. Ultra\n3. Premium\nPilihan : ";
        cin >> pilihanMembership;
    } while (pilihanMembership < 1 || pilihanMembership > 3);

    if (pilihanMembership == 1)
        daftarMember[*jumlahMember].informasiMembership = {"Reguler", 1};
    else if (pilihanMembership == 2)
        daftarMember[*jumlahMember].informasiMembership = {"Ultra", 6};
    else
        daftarMember[*jumlahMember].informasiMembership = {"Premium", 24};

    (*jumlahMember)++;
    cout << "Member berhasil ditambahkan.\n";
}

void lihatMember(MemberGym daftarMember[], int jumlahMember)
{
    if (jumlahMember == 0)
    {
        cout << "Data masih kosong.\n";
        return;
    }

    cout << "\n+----+---------------+------+-------------+--------+\n";
    cout << "| ID | Nama          | Umur | Membership  | Durasi |  \n";
    cout << "+----+---------------+------+-------------+--------+  \n";

    for (int i = 0; i < jumlahMember; i++)
    {
        cout << "| " << setw(2) << daftarMember[i].idMember << " | "
            << setw(13) << left << daftarMember[i].namaMember << " | "
            << setw(4) << right << daftarMember[i].umurMember << " | "
            << setw(11) << left << daftarMember[i].informasiMembership.jenisMembership << " | "
            << setw(6) << right << daftarMember[i].informasiMembership.durasiBulan << " |\n";
    }

    cout << "+----+---------------+------+-------------+--------+\n";
    cout << "Total Member: " << hitungMemberRekursif(jumlahMember) << endl;
}

void updateMember(MemberGym daftarMember[], int jumlahMember)
{
    if (jumlahMember == 0)
    {
        cout << "Data member kosong, tidak ada yang bisa diupdate.\n";
        return;
    }

    int id;
    bool ditemukan = false;
    cout << "Masukkan ID Member: ";
    cin >> id;

    for (int i = 0; i < jumlahMember; i++)
    {
        if (daftarMember[i].idMember == id)
        {
            ditemukan = true;
            cout << "Nama Baru: ";
            cin >> daftarMember[i].namaMember;

            do
            {
                cout << "Umur Baru: ";
                cin >> daftarMember[i].umurMember;
            } while (daftarMember[i].umurMember < 0);

            int pilihan;
            do
            {
                cout << "\n1. Reguler\n2. Ultra\n3. Premium\nPilihan : ";
                cin >> pilihan;
            } while (pilihan < 1 || pilihan > 3);

            if (pilihan == 1)
                daftarMember[i].informasiMembership = {"Reguler", 1};
            else if (pilihan == 2)
                daftarMember[i].informasiMembership = {"Ultra", 6};
            else
                daftarMember[i].informasiMembership = {"Premium", 24};

            cout << "Data berhasil diupdate.\n";
            return;
        }
    }
    if (!ditemukan) cout << "ID tidak ditemukan.\n";
}

void hapusMember(MemberGym daftarMember[], int *jumlahMember)
{
    if (*jumlahMember == 0)
    {
        cout << "Data member kosong, tidak ada yang bisa dihapus.\n";
        return;
    }

    int id;
    cout << "Masukkan ID: ";
    cin >> id;

    for (int i = 0; i < *jumlahMember; i++)
    {
        if (daftarMember[i].idMember == id)
        {
            for (int j = i; j < *jumlahMember - 1; j++)
                daftarMember[j] = daftarMember[j + 1];

            (*jumlahMember)--;
            cout << "Member berhasil dihapus.\n";
            return;
        }
    }
    cout << "ID tidak ditemukan.\n";
}

int hitungMemberRekursif(int jumlahMember)
{
    if (jumlahMember == 0) return 0;
    return 1 + hitungMemberRekursif(jumlahMember - 1);
}

void bubbleSortNama(MemberGym arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j].namaMember > arr[j + 1].namaMember)
                swap(arr[j], arr[j + 1]);
}

void selectionSortUmur(MemberGym arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int max = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j].umurMember > arr[max].umurMember)
                max = j;
        swap(arr[i], arr[max]);
    }
}

void insertionSortDurasi(MemberGym arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        MemberGym temp = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].informasiMembership.durasiBulan > temp.informasiMembership.durasiBulan)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = temp;
    }
}


void searchIDLinear(MemberGym *daftarMember, int *jumlahMember, int *idDicari)
{
    bool ditemukan = false;
    for (int i = 0; i < *jumlahMember; i++)
    {
        if (daftarMember[i].idMember == *idDicari)
        {
            ditemukan = true;
            cout << "\n[ Data Member Ditemukan ]\n";
            cout << "ID Member  : " << daftarMember[i].idMember << endl;
            cout << "Nama       : " << daftarMember[i].namaMember << endl;
            cout << "Umur       : " << daftarMember[i].umurMember << endl;
            cout << "Membership : " << daftarMember[i].informasiMembership.jenisMembership << endl;
            break;
        }
    }
    if (!ditemukan) cout << "\nID " << *idDicari << " tidak ditemukan.\n";
}

void searchNamaBinary(MemberGym *daftarMember, int *jumlahMember, string *namaDicari)
{
    bubbleSortNama(daftarMember, *jumlahMember);

    int low = 0, high = *jumlahMember - 1;
    bool ditemukan = false;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (daftarMember[mid].namaMember == *namaDicari)
        {
            ditemukan = true;
            cout << "\n[ Data Member Ditemukan ]\n";
            cout << "ID Member  : " << daftarMember[mid].idMember << endl;
            cout << "Nama       : " << daftarMember[mid].namaMember << endl;
            cout << "Umur       : " << daftarMember[mid].umurMember << endl;
            cout << "Membership : " << daftarMember[mid].informasiMembership.jenisMembership << endl;
            break;
        }
        if (daftarMember[mid].namaMember < *namaDicari) low = mid + 1;
        else high = mid - 1;
    }
    if (!ditemukan) cout << "\nNama '" << *namaDicari << "' tidak ditemukan.\n";
}
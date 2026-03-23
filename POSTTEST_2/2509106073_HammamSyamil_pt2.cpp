#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct Hewan {
    int id;
    string nama;
    string jenis; 
    double harga;
};

int globalid = 1;

void tukar(Hewan* a, Hewan* b) {
    Hewan temp = *a;
    *a = *b;
    *b = temp;
}

void tambahData(Hewan*& arr, int& n) {
    if (n >= 100) {
        cout << "[Gagal] Kapasitas penuh!" << endl;
        return;
    }

    cout << "\n--- Tambah Data Hewan ---\n";
    cin.ignore();

    (arr + n)->id = globalid;
    cout << "ID Otomatis: " << globalid++ << endl;

    cout << "Nama Hewan: ";
    getline(cin, (arr + n)->nama);

    cout << "Jenis: ";
    getline(cin, (arr + n)->jenis);

    cout << "Harga: ";
    cin >> (arr + n)->harga;

    n++;
    cout << "[Sukses] Data ditambahkan.\n";
}

void tampilkanData(Hewan* arr, int n) {
    if (n == 0) {
        cout << "\n[Info] Data kosong.\n";
        return;
    }

    cout << "\n" << setfill('=') << setw(60) << "=" << endl;
    cout << setfill(' ') << left << setw(5) << "ID" 
         << setw(20) << "Nama" 
         << setw(15) << "Jenis" 
         << "Harga" << endl;
    cout << setfill('-') << setw(60) << "-" << setfill(' ') << endl;

    for (int i = 0; i < n; i++) {
        cout << left << setw(5) << (arr + i)->id
             << setw(20) << (arr + i)->nama
             << setw(15) << (arr + i)->jenis
             << "Rp" << fixed << setprecision(0) << (arr + i)->harga << endl;
    }

    cout << setfill('=') << setw(60) << "=" << setfill(' ') << endl;
}

void sortByID(Hewan* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((arr + j)->id > (arr + j + 1)->id) {
                tukar((arr + j), (arr + j + 1));
            }
        }
    }
}

void bubbleSortNama(Hewan* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((arr + j)->nama > (arr + j + 1)->nama) {
                tukar((arr + j), (arr + j + 1));
            }
        }
    }
    cout << "[Sukses] Diurutkan berdasarkan Nama.\n";
}

void selectionSortHarga(Hewan* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if ((arr + j)->harga < (arr + min)->harga) {
                min = j;
            }
        }
        tukar((arr + i), (arr + min));
    }
    cout << "[Sukses] Diurutkan berdasarkan Harga.\n";
}

void linearSearchNama(Hewan* arr, int n, string target) {
    bool found = false;

    cout << "\n--- Proses Linear Search ---\n";

    for (int i = 0; i < n; i++) {
        cout << "Iterasi ke-" << i+1 
             << " | Alamat: " << (arr + i)
             << " | Nama: " << (arr + i)->nama << endl;

        if ((arr + i)->nama == target) {
            cout << ">> DITEMUKAN!\n";

            tukar((arr + i), (arr + 0));

            cout << ">> Data dipindah ke posisi depan.\n";
            tampilkanData(arr, n);
            found = true;
            break;
        }
    }

    if (!found)
        cout << ">> Tidak ditemukan.\n";
}

int fibonacciSearchID(Hewan* arr, int n, int x) {
    cout << "[Info] Data diurutkan berdasarkan ID dulu.\n";
    sortByID(arr, n);
    int fib2 = 0;
    int fib1 = 1;
    int fib = fib1 + fib2;
    while (fib < n) {
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }
    int offset = -1;
    while (fib > 1) {
        int i = offset + fib2;
        if (i >= n) i = n - 1;
        if ((arr + i)->id < x) {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        }
        else if ((arr + i)->id > x) {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        }
        else {
            tukar((arr + i), (arr + 0));
            return 0;
        }
    }
    if (fib1 && offset + 1 < n && (arr + offset + 1)->id == x) {
        tukar((arr + offset + 1), (arr + 0));
        return 0;
    }
    return -1;
}
int main() {
    Hewan petshop[100];
    Hewan* ptr = petshop; 
    int n = 0;
    int pilih;
    do {
        cout << "\n=== PAWCARE PETSHOP ===\n";
        cout << "1. Tambah Data\n";
        cout << "2. Tampilkan Data\n";
        cout << "3. Cari Nama\n";
        cout << "4. Cari ID\n";
        cout << "5. Sort Nama\n";
        cout << "6. Sort Harga\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;
        switch (pilih) {
            case 1:
                tambahData(ptr, n);
                break;
            case 2:
                tampilkanData(ptr, n);
                break;
            case 3: {
                string nama;
                cout << "Cari nama: ";
                cin.ignore();
                getline(cin, nama);
                linearSearchNama(ptr, n, nama);
                break;
            }
            case 4: {
                int id;
                cout << "Cari ID: ";
                cin >> id;
                int hasil = fibonacciSearchID(ptr, n, id);
                if (hasil != -1) {
                    cout << ">> Data ditemukan & dipindah ke depan.\n";
                    tampilkanData(ptr, n);
                } else {
                    cout << ">> Tidak ditemukan.\n";
                }
                break;
            }
            case 5:
                bubbleSortNama(ptr, n);
                break;
            case 6:
                selectionSortHarga(ptr, n);
                break;
        }

    } while (pilih != 0);

    return 0;
}
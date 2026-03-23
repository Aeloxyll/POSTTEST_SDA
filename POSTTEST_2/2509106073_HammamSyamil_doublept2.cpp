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

void quickSortID(Hewan* arr, int low, int high) {
    if (low < high) {
        int pivot = (arr + high)->id;
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if ((arr + j)->id < pivot) {
                i++;
                tukar((arr + i), (arr + j));
            }
        }

        tukar((arr + i + 1), (arr + high));
        int pi = i + 1;

        quickSortID(arr, low, pi - 1);
        quickSortID(arr, pi + 1, high);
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
    quickSortID(arr, 0, n - 1);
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
void buildBadChar(string pattern, int badChar[256]) {
    for (int i = 0; i < 256; i++)
        badChar[i] = -1;

    for (int i = 0; i < pattern.size(); i++)
        badChar[(int)pattern[i]] = i;
}
void boyerMooreSearch(Hewan* arr, int n, string target) {
    int m = target.size();
    int badChar[256];

    buildBadChar(target, badChar);

    bool found = false;

    cout << "\n--- Boyer-Moore Search ---\n";

    for (int k = 0; k < n; k++) {
        string text = (arr + k)->nama;
        int nText = text.size();

        int s = 0; 

        while (s <= (nText - m)) {
            int j = m - 1;

            while (j >= 0 && target[j] == text[s + j])
                j--;

            if (j < 0) {
                cout << ">> Ditemukan pada data ke-" << k
                     << " (Nama: " << text << ")\n";

                tukar((arr + k), (arr + 0));
                cout << ">> Data dipindah ke posisi depan.\n";
                tampilkanData(arr, n);
                
                found = true;
                break;
            } else {
                s += max(1, j - badChar[(int)text[s + j]]);
            }
        }

        if (found) break;
    }

    if (!found)
        cout << ">> Tidak ditemukan.\n";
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
        cout << "4. Cari Nama (Boyer-Moore)\n";
        cout << "5. Cari ID\n";
        cout << "6. Sort Nama\n";
        cout << "7. Sort Harga\n";
        cout << "8. Sort ID\n";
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
            case 4:
                {
                    string nama;
                    cout << "Cari nama (Boyer-Moore): ";
                    cin.ignore();
                    getline(cin, nama);
                    boyerMooreSearch(ptr, n, nama);
                }
                break;
            case 5: {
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
            case 6:
                bubbleSortNama(ptr, n);
                break;
            case 7:
                selectionSortHarga(ptr, n);
                break;
            case 8:
                quickSortID(ptr, 0, n - 1);
                cout << "[Sukses] Diurutkan berdasarkan ID.\n";
                break;
        }

    } while (pilih != 0);
    return 0;
}
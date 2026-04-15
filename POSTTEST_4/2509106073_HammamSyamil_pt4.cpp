#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct Hewan {
    int id;
    string nama;
    string jenis; 
    double harga;
    Hewan* next;
};

struct Queue {
    Hewan* front;
    Hewan* rear;
};

struct Stack {
    Hewan* top;
};

int globalid = 1;

void tukar(Hewan* a, Hewan* b) {
    int tempId = a->id;
    string tempNama = a->nama;
    string tempJenis = a->jenis;
    double tempHarga = a->harga;

    a->id = b->id;
    a->nama = b->nama;
    a->jenis = b->jenis;
    a->harga = b->harga;

    b->id = tempId;
    b->nama = tempNama;
    b->jenis = tempJenis;
    b->harga = tempHarga;
}

void tambahData(Hewan*& head, int& n) {
    Hewan* newNode = new Hewan;
    newNode->id = globalid++;
    cin.ignore();
    cout << "\n--- Tambah Data Hewan ---\n";
    cout << "ID Otomatis: " << newNode->id << endl;
    cout << "Nama Hewan: "; getline(cin, newNode->nama);
    cout << "Jenis: "; getline(cin, newNode->jenis);
    cout << "Harga: "; cin >> newNode->harga;
    newNode->next = nullptr;

    if (!head) {
        head = newNode;
    } else {
        Hewan* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }
    n++;
    cout << "[Sukses] Data ditambahkan.\n";
}

void tampilkanData(Hewan* head) {
    if (!head) {
        cout << "\n[Info] Data kosong.\n";
        return;
    }

    cout << "\n" << setfill('=') << setw(60) << "=" << endl;
    cout << setfill(' ') << left << setw(5) << "ID" 
         << setw(20) << "Nama" 
         << setw(15) << "Jenis" 
         << "Harga" << endl;
    cout << setfill('-') << setw(60) << "-" << setfill(' ') << endl;

    Hewan* temp = head;
    while (temp) {
        cout << left << setw(5) << temp->id
             << setw(20) << temp->nama
             << setw(15) << temp->jenis
             << "Rp" << fixed << setprecision(0) << temp->harga << endl;
        temp = temp->next;
    }
    cout << setfill('=') << setw(60) << "=" << setfill(' ') << endl;
}

void sortByID(Hewan* head, int n) {
    for (int i = 0; i < n - 1; i++) {
        Hewan* curr = head;
        for (int j = 0; j < n - i - 1; j++) {
            if (curr->id > curr->next->id) {
                tukar(curr, curr->next);
            }
            curr = curr->next;
        }
    }
}

void bubbleSortNama(Hewan* head, int n) {
    for (int i = 0; i < n - 1; i++) {
        Hewan* curr = head;
        for (int j = 0; j < n - i - 1; j++) {
            if (curr->nama > curr->next->nama) {
                tukar(curr, curr->next);
            }
            curr = curr->next;
        }
    }
    cout << "[Sukses] Diurutkan berdasarkan Nama.\n";
}

void selectionSortHarga(Hewan* head, int n) {
    for (Hewan* i = head; i != nullptr && i->next != nullptr; i = i->next) {
        Hewan* min = i;
        for (Hewan* j = i->next; j != nullptr; j = j->next) {
            if (j->harga < min->harga) min = j;
        }
        tukar(i, min);
    }
    cout << "[Sukses] Diurutkan berdasarkan Harga.\n";
}

void linearSearchNama(Hewan* head, int n, string target) {
    Hewan* temp = head;
    int iterasi = 1;
    bool found = false;
    cout << "\n--- Proses Linear Search ---\n";
    while (temp) {
        cout << "Iterasi ke-" << iterasi++ << " | Alamat: " << temp << " | Nama: " << temp->nama << endl;
        if (temp->nama == target) {
            cout << ">> DITEMUKAN!\n";
            tukar(head, temp);
            cout << ">> Data dipindah ke posisi depan.\n";
            tampilkanData(head);
            found = true;
            break;
        }
        temp = temp->next;
    }
    if (!found) cout << ">> Tidak ditemukan.\n";
}

int fibonacciSearchID(Hewan* head, int n, int x) {
    sortByID(head, n);
    int fib2 = 0, fib1 = 1, fib = 1;
    while (fib < n) {
        fib2 = fib1; fib1 = fib; fib = fib1 + fib2;
    }
    int offset = -1;
    while (fib > 1) {
        int i = min(offset + fib2, n - 1);
        Hewan* nodeI = head;
        for(int k=0; k<i; k++) nodeI = nodeI->next;

        if (nodeI->id < x) {
            fib = fib1; fib1 = fib2; fib2 = fib - fib1; offset = i;
        } else if (nodeI->id > x) {
            fib = fib2; fib1 = fib1 - fib2; fib2 = fib - fib1;
        } else {
            tukar(head, nodeI);
            return 0;
        }
    }
    Hewan* last = head;
    for(int k=0; k<offset+1 && last; k++) last = last->next;
    if (fib1 && last && last->id == x) {
        tukar(head, last);
        return 0;
    }
    return -1;
}

void enqueue(Queue* q, Hewan data) {
    Hewan* newNode = new Hewan;
    *newNode = data;
    newNode->next = nullptr;
    if (!q->rear) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    cout << "[Sukses] " << data.nama << " masuk antrian.\n";
}

Hewan dequeue(Queue* q) {
    if (!q->front) {
        cout << "[Underflow] Antrian kosong!\n";
        return {0, "", "", 0, nullptr};
    }
    Hewan* temp = q->front;
    Hewan res = *temp;
    q->front = q->front->next;
    if (!q->front) q->rear = nullptr;
    delete temp;
    return res;
}

void push(Stack* s, Hewan data) {
    Hewan* newNode = new Hewan;
    *newNode = data;
    newNode->next = s->top;
    s->top = newNode;
    cout << "[Sukses] " << data.nama << " dicatat ke riwayat.\n";
}

void pop(Stack* s) {
    if (!s->top) {
        cout << "[Underflow] Riwayat kosong!\n";
        return;
    }
    Hewan* temp = s->top;
    cout << "[Sukses] Menghapus riwayat: " << temp->nama << endl;
    s->top = s->top->next;
    delete temp;
}

void peek(Queue* q, Stack* s) {
    cout << "\n--- PEEK DATA ---\n";
    if (q->front) cout << "Antrian terdepan: " << q->front->nama << " [ID: " << q->front->id << "]\n";
    else cout << "Antrian terdepan: (Kosong)\n";
    if (s->top) cout << "Riwayat terakhir: " << s->top->nama << " [ID: " << s->top->id << "]\n";
    else cout << "Riwayat terakhir: (Kosong)\n";
}

void tampilSemuaAntrian(Queue* q) {
    if (!q->front) {
        cout << "\n[Info] Antrian kosong.\n";
        return;
    }
    cout << "\n--- DAFTAR ANTRIAN ---\n";
    Hewan* temp = q->front;
    int i = 1;
    while (temp) {
        cout << i++ << ". " << temp->nama << " [" << temp->id << "]\n";
        temp = temp->next;
    }
}

void tampilSemuaRiwayat(Stack* s) {
    if (!s->top) {
        cout << "\n[Info] Riwayat kosong.\n";
        return;
    }
    cout << "\n--- DAFTAR RIWAYAT TINDAKAN ---\n";
    Hewan* temp = s->top;
    while (temp) {
        cout << "- " << temp->nama << " [" << temp->id << "]\n";
        temp = temp->next;
    }
}

void menuKlinik(Hewan* head, Queue* q, Stack* s) {
    int pil;
    do {
        cout << "\n--- MENU KLINIK ---\n";
        cout << "1. Tambah ke Antrian\n";
        cout << "2. Panggil Pasien & Catat Riwayat\n";
        cout << "3. Hapus Riwayat Terakhir\n";
        cout << "4. Lihat Front & Top\n";
        cout << "5. Tampil Semua Antrian\n";
        cout << "6. Tampil Semua Riwayat\n";
        cout << "0. Kembali\n";
        cout << "Pilih: "; cin >> pil;
        switch (pil) {
            case 1: {
                if (!head) { cout << "Data hewan kosong!\n"; break; }
                int id; cout << "Masukkan ID Hewan: "; cin >> id;
                Hewan* temp = head;
                bool found = false;
                while (temp) {
                    if (temp->id == id) { enqueue(q, *temp); found = true; break; }
                    temp = temp->next;
                }
                if (!found) cout << "ID tidak ditemukan!\n";
                break;
            }
            case 2: {
                if (q->front) {
                    Hewan h = dequeue(q);
                    cout << "Memproses pasien: " << h.nama << endl;
                    push(s, h);
                } else cout << "Antrian kosong!\n";
                break;
            }
            case 3: pop(s); break;
            case 4: peek(q, s); break;
            case 5: tampilSemuaAntrian(q); break;
            case 6: tampilSemuaRiwayat(s); break;
        }
    } while (pil != 0);
}

int main() {
    Hewan* listHewan = nullptr;
    Queue q = {nullptr, nullptr};
    Stack s = {nullptr};
    int n = 0, pilih;
    do {
        cout << "\n=== PAWCARE PETSHOP ===\n";
        cout << "1. Tambah Data\n";
        cout << "2. Tampilkan Data\n";
        cout << "3. Cari Nama\n";
        cout << "4. Cari ID\n";
        cout << "5. Sort Nama\n";
        cout << "6. Sort Harga\n";
        cout << "7. Menu Antrian & Riwayat\n";
        cout << "0. Keluar\n";
        cout << "Pilih: "; cin >> pilih;
        switch (pilih) {
            case 1: tambahData(listHewan, n); break;
            case 2: tampilkanData(listHewan); break;
            case 3: {
                string nm; cout << "Cari nama: "; cin.ignore(); getline(cin, nm);
                linearSearchNama(listHewan, n, nm); break;
            }
            case 4: {
                int id; cout << "Cari ID: "; cin >> id;
                if (fibonacciSearchID(listHewan, n, id) != -1) {
                    cout << ">> Data ditemukan & dipindah ke depan.\n";
                    tampilkanData(listHewan);
                } else cout << ">> Tidak ditemukan.\n";
                break;
            }
            case 5: bubbleSortNama(listHewan, n); break;
            case 6: selectionSortHarga(listHewan, n); break;
            case 7: menuKlinik(listHewan, &q, &s); break;
        }
    } while (pilih != 0);
    return 0;
}
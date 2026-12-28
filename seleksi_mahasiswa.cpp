// ============================================================
// Sistem Pengurutan Hasil Seleksi Mahasiswa (Proyek UAS)
// Algoritma Pemrograman - Informatika UHN I Gusti Bagus Sugriwa
// Nama : Gde Bagus Tegar Arifnata | NIM : 2615231029
//
// Fungsi inti  : selectionSortMenurun(), tentukanStatus(), cariPeserta()
// Fungsi bantu : inputData(), tampilHasil()
// Algoritma    : Selection Sort (menurun) dan Linear Search (nama)
// ============================================================
#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
using namespace std;

const int MAKS_PESERTA = 10;   // batas jumlah peserta
const int BATAS_LULUS  = 75;   // nilai >= 75 -> LULUS (ketentuan contoh)

struct Peserta {
    string nama;
    int nilai;
};

// ---------- Fungsi bantu untuk validasi input ----------

// Mengubah angka menjadi teks. Dipakai sebagai pengganti to_string() agar program
// tetap bisa dikompilasi di Dev-C++ / TDM-GCC lama yang belum mengaktifkan C++11.
string angkaKeTeks(int x) {
    ostringstream os;
    os << x;
    return os.str();
}

// Membaca satu baris. Jika input habis (EOF), program berhenti agar tidak berulang tanpa akhir.
string bacaBaris(const string &prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {
        cout << "\nInput berakhir sebelum data lengkap. Program dihentikan." << endl;
        exit(1);
    }
    size_t awal = s.find_first_not_of(" \t\r");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r");
    return s.substr(awal, akhir - awal + 1);
}

// true jika s hanya berisi digit 0-9 (tanpa tanda, titik, atau huruf), maksimal 9 digit.
bool adalahAngka(const string &s) {
    if (s.empty() || s.size() > 9) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

// true jika nama tidak kosong dan tidak mengandung spasi (satu kata).
bool namaValid(const string &s) {
    if (s.empty()) return false;
    return s.find_first_of(" \t") == string::npos;
}

// ---------- Fungsi bantu: membaca dan memeriksa input ----------
void inputData(Peserta data[], int &n) {
    string teks = bacaBaris("Jumlah peserta (1-10): ");
    while (!adalahAngka(teks) || atoi(teks.c_str()) < 1 || atoi(teks.c_str()) > MAKS_PESERTA) {
        cout << "Jumlah peserta harus 1 sampai 10" << endl;
        teks = bacaBaris("Jumlah peserta (1-10): ");
    }
    n = atoi(teks.c_str());

    for (int i = 0; i < n; i++) {
        string nama = bacaBaris("Nama peserta ke-" + angkaKeTeks(i + 1) + " (satu kata): ");
        while (!namaValid(nama)) {
            cout << "Nama harus satu kata dan tidak kosong" << endl;
            nama = bacaBaris("Nama peserta ke-" + angkaKeTeks(i + 1) + " (satu kata): ");
        }
        data[i].nama = nama;

        string nilai = bacaBaris("Nilai " + nama + " (0-100): ");
        while (!adalahAngka(nilai) || atoi(nilai.c_str()) > 100) {
            cout << "Nilai tidak valid" << endl;
            nilai = bacaBaris("Nilai " + nama + " (0-100): ");
        }
        data[i].nilai = atoi(nilai.c_str());
    }
}

// ---------- Fungsi inti 1: Selection Sort menurun ----------
// Pada tiap putaran i, cari nilai terbesar di data[i..n-1] lalu tukar ke posisi i.
// Perbandingan memakai ">" sehingga nilai yang sama tidak saling ditukar.
void selectionSortMenurun(Peserta data[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int indeksTerbesar = i;
        for (int j = i + 1; j < n; j++) {
            if (data[j].nilai > data[indeksTerbesar].nilai) {
                indeksTerbesar = j;
            }
        }
        if (indeksTerbesar != i) {
            Peserta sementara = data[i];
            data[i] = data[indeksTerbesar];
            data[indeksTerbesar] = sementara;
        }
    }
}

// ---------- Fungsi inti 2: status kelulusan ----------
string tentukanStatus(int nilai) {
    if (nilai >= BATAS_LULUS) return "LULUS";
    return "TIDAK LULUS";
}

// ---------- Fungsi inti 3: Linear Search berdasarkan nama ----------
// Mengembalikan indeks peserta, atau -1 jika tidak ditemukan.
int cariPeserta(const Peserta data[], int n, const string &cariNama) {
    int posisi = -1;
    for (int i = 0; i < n; i++) {
        if (data[i].nama == cariNama) {
            posisi = i;
            break;
        }
    }
    return posisi;
}

// ---------- Fungsi bantu: menampilkan tabel peringkat ----------
void tampilHasil(const Peserta data[], int n) {
    cout << "\nPeringkat | Nama | Nilai | Status" << endl;
    for (int k = 0; k < n; k++) {
        cout << k + 1 << " | " << data[k].nama << " | " << data[k].nilai
             << " | " << tentukanStatus(data[k].nilai) << endl;
    }
}

int main() {
    Peserta data[MAKS_PESERTA];
    int n = 0;

    inputData(data, n);
    selectionSortMenurun(data, n);
    tampilHasil(data, n);

    string cariNama = bacaBaris("\nNama yang dicari: ");
    int posisi = cariPeserta(data, n, cariNama);
    if (posisi != -1) {
        cout << cariNama << " berada di peringkat " << posisi + 1
             << " dengan nilai " << data[posisi].nilai << endl;
    } else {
        cout << "Peserta tidak ditemukan" << endl;
    }
    return 0;
}

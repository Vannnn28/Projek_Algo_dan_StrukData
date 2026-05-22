#include <iostream>
#include <iomanip>
using namespace std;

struct Tamu {
    int id;
    string nama;
    string kategori;
    string alamat;
    Tamu *kiri, *kanan;
};

Tamu *awal  = NULL, *akhir = NULL;
int id_otomatis = 1;

void simpanFile() {
    FILE *fp = fopen("tamu.txt", "w");
    if (fp == NULL) return;

    Tamu *bantu = awal;
    while (bantu != NULL) {
        fprintf(fp, "%d|%s|%s|%s\n", bantu->id, bantu->nama.c_str(), bantu->kategori.c_str(), bantu->alamat.c_str());
        bantu = bantu->kanan;
    } 
    fclose(fp);
}

void bacaFile() {
    FILE *fp = fopen("tamu.txt", "r");
    if (fp == NULL) return;

    Tamu *bantu;
    while (true) {
        bantu = new Tamu;

        char nama[100], kategori[20], alamat[100];

        int hasil = fscanf(fp, "%d|%99[^|]|%19[^|]|%99[^\n]\n", &bantu->id, nama, kategori, alamat);
        if (hasil != 4) {
            delete bantu;
            break;
        }

        bantu->nama = nama;
        bantu->kategori = kategori;
        bantu->alamat = alamat;

        bantu->kiri = NULL;
        bantu->kanan = NULL;

        if (awal == NULL) {
            awal = bantu;
            akhir = bantu;
        } else {
            bantu->kiri = akhir;
            akhir->kanan = bantu;
            akhir = bantu;
        }

        if (bantu->id >= id_otomatis)
            id_otomatis = bantu->id + 1;
    } 
    fclose(fp);
}

void tambahTamu() {
    cout << endl << "===== TAMBAH TAMU =====" << endl << endl;

    Tamu *bantu = new Tamu;
    bantu->kiri = NULL;
    bantu->kanan = NULL;
    bantu->id = id_otomatis++;

    cout << "ID Tamu         : " << bantu->id << endl;
    cin.ignore();
    cout << "Masukkan Nama   : "; getline(cin, bantu->nama);
    cout << "Masukkan Kategori (VIP/Reguler)  : "; getline(cin, bantu->kategori);
    while (bantu->kategori != "VIP" and bantu->kategori != "Reguler") {
        cout << "> Kategori harus VIP atau Reguler!" << endl;
        cout << "Masukkan Kategori (VIP/Reguler)  : ";
        getline(cin, bantu->kategori);
    }
    cout << "Masukkan Alamat : "; getline(cin, bantu->alamat);

    if (awal == NULL) {
        awal = bantu;
        akhir = bantu;
    } else {
        bantu->kiri = akhir;
        akhir->kanan = bantu;
        akhir = bantu;
    }
    cout << endl << "Data tamu berhasil ditambahkan!" << endl;
    simpanFile();
}

void tampilData() {
    if (awal == NULL) {
        cout << endl << "Belum ada data tamu." << endl;
        return;
    }
    cout << endl << "===== DATA TAMU =====" << endl << endl;
    cout << "--------------------------------------------------------------------------------" << endl;
    cout << left << setw(6) << "ID" << setw(40) << "Nama Lengkap" << setw(14) << "Kategori" << "Alamat" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;

    Tamu *bantu = awal;
    while (bantu != NULL) {
        cout << left << setw(6) << bantu->id << setw(40) << bantu->nama << setw(14) << bantu->kategori << bantu->alamat << endl;
        bantu = bantu->kanan;
    }
    cout << "--------------------------------------------------------------------------------" << endl;
}

void cariTamu() {
    if (awal == NULL) {
        cout << endl << "Belum ada data tamu." << endl;
        return;
    }
    int pilihan_cari;

    cout << endl << "===== CARI TAMU =====" << endl << endl;
    cout << "1. Cari berdasarkan ID" << endl;
    cout << "2. Cari berdasarkan Nama" << endl;
    cout << "Pilihan : ";
    cin >> pilihan_cari;

    Tamu *bantu = awal;
    bool ditemukan = false;

    if (pilihan_cari == 1) {
        int cari_id;
        cout << "Masukkan ID Tamu : ";
        cin >> cari_id;

        while (bantu != NULL) {
            if (bantu->id == cari_id) {
                cout << endl << "Data ditemukan!" << endl;
                cout << "----------------------------" << endl;
                cout << "ID        : " << bantu->id << endl;
                cout << "Nama      : " << bantu->nama << endl;
                cout << "Kategori  : " << bantu->kategori << endl;
                cout << "Alamat    : " << bantu->alamat << endl;
                cout << "----------------------------" << endl;
                ditemukan = true;
                break;
            }
            bantu = bantu->kanan;
        }
    } else if (pilihan_cari == 2) {
        string cari_nama; cin.ignore();
        cout << "Masukkan Nama Tamu : "; getline(cin, cari_nama);

        while (bantu != NULL) {
            if (bantu->nama == cari_nama) {
                cout << endl << "Data ditemukan!" << endl;
                cout << "----------------------------" << endl;
                cout << "ID        : " << bantu->id << endl;
                cout << "Nama      : " << bantu->nama << endl;
                cout << "Kategori  : " << bantu->kategori << endl;
                cout << "Alamat    : " << bantu->alamat << endl;
                cout << "----------------------------" << endl;
                ditemukan = true;
            } 
            bantu = bantu->kanan;
        }
    } else {
        cout << endl << "Pilihan tidak valid!" << endl;
        return;
    }
    if (ditemukan == false) cout << endl << "Data tamu tidak ditemukan!" << endl;
}

void sortingData() {
    if (awal == NULL) {
        cout << endl << "Belum ada data tamu." << endl;
        return;
    }
    if (awal->kanan == NULL) {
        cout << endl << "Data hanya 1, tidak perlu sorting." << endl;
        return;
    }
    int pilihan_sorting;
    cout << endl << "===== SORTING DATA =====" << endl << endl;
    cout << "1. Sorting berdasarkan ID (Descending)" << endl;
    cout << "2. Sorting berdasarkan Nama" << endl;
    cout << "Pilihan : ";
    cin >> pilihan_sorting;
    if (pilihan_sorting != 1 and pilihan_sorting != 2) {
        cout << endl << "Pilihan tidak valid!" << endl;
        return;
    }

    Tamu data[100];
    int jumlah = 0;
    Tamu *bantu = awal;

    while (bantu != NULL and jumlah < 100) {
        data[jumlah] = *bantu;
        jumlah++;
        bantu = bantu->kanan;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            bool tukar = false;
            if (pilihan_sorting == 1 and data[j].id < data[j + 1].id) tukar = true;
            else if (pilihan_sorting == 2 and data[j].nama > data[j + 1].nama) tukar = true;
            if (tukar) {
                Tamu sementara = data[j];
                data[j] = data[j + 1];
                data[j + 1] = sementara;
            }
        }
    }

    cout << endl << "===== DATA SETELAH SORTING =====" << endl << endl;
	cout << "--------------------------------------------------------------------------------" << endl;
	cout << left << setw(6) << "ID" << setw(40) << "Nama Lengkap" << setw(14) << "Kategori" << "Alamat" << endl;
	cout << "--------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < jumlah; i++)
        cout << left << setw(6) << data[i].id << setw(40) << data[i].nama << setw(14) << data[i].kategori << data[i].alamat << endl;
    cout << "--------------------------------------------------------------------------------" << endl;
}

void hapusTamu() {
    if (awal == NULL) {
        cout << endl << "Belum ada data tamu." << endl;
        return;
    }
    int cari_id;
    cout << endl << "===== HAPUS TAMU =====" << endl << endl;
    cout << "Masukkan ID Tamu : "; cin >> cari_id;

    Tamu *bantu = awal;
    while (bantu != NULL and bantu->id != cari_id) bantu = bantu->kanan;

    cout << endl;
    if (bantu == NULL) {
        cout << "Tamu tidak ditemukan!" << endl;
        return;
    }

    if (bantu->kiri != NULL) bantu->kiri->kanan = bantu->kanan;
    else awal = bantu->kanan;

    if (bantu->kanan != NULL) bantu->kanan->kiri = bantu->kiri;
    else akhir = bantu->kiri;

    cout << "> Tamu '" << bantu->nama << "' berhasil dihapus!" << endl;
    delete bantu;
    simpanFile();
}

int main() {
    bacaFile();
    int pilihan;
    do {
        cout << endl << "======================================" << endl;
        cout << "    SISTEM MANAJEMEN TAMU UNDANGAN  " << endl;
        cout << "======================================" << endl;
        cout << "1. Tambah Tamu" << endl;
        cout << "2. Tampilkan Semua Tamu" << endl;
        cout << "3. Cari Tamu " << endl;
        cout << "4. Sorting Data" << endl;
        cout << "5. Hapus Tamu" << endl;
        cout << "6. Keluar"<< endl;
        cout << "======================================" << endl;
        cout << "Pilihan : ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: tambahTamu(); break;
            case 2: tampilData(); break;
            case 3: cariTamu(); break;
            case 4: sortingData(); break;
            case 5: hapusTamu(); break;
            case 6: cout << endl << "Program Selesai!" << endl; break;
            default: cout << endl << "Pilihan tidak valid!" << endl;
        }
    } while (pilihan != 6);
}

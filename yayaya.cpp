#include <iostream>
#include <string>
using namespace std;

// Menampilkan menu yang akan dipilih oleh siswa untuk menjalankan perintah
void tampilkanMenu() {
    cout << "\nPilihan menu:\n";
    cout << "1. Lihat tabel ('T')\n";
    cout << "2. Lihat pinjaman saya ('S')\n";
    cout << "3. Pinjam buku ('P')\n";
    cout << "4. Kembalikan buku ('K')\n";
    cout << "5. Keluar ('L')\n";
    cout << "Your input: ";
}

// Struct data buku yang terdapat di perpustakaan yang berisi id, judul, pengarang, penerbit, dan status ketersediaan dan yang nantinya akan ditampilkan melalui fungsi void tampilkanDaftarBuku
struct daftarBuku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    int tersedia;
};

// Menampilkan tabel daftar seluruh buku yang terdapat di perpustakaan
void tampilkanDaftarBuku(daftarBuku data[], int jumlahData) {
    cout << "\nID | JUDUL | PENGARANG | PENERBIT | TERSEDIA\n";
    cout << "------------------------------------------------\n";
    //Pengulangan untuk menampilkan seluruh daftar buku di perpustakaan
    for (int i = 0; i < jumlahData; i++) {
        cout << data[i].id << " | "
             << data[i].judul << " | "
             << data[i].pengarang << " | "
             << data[i].penerbit << " | ";
        //Untuk menampilkan status buku yang jika tersedia maka akan menampilkan 1 begitupun sebaliknya jika tidak tersedia maka akan menampilkan 0
        if (data[i].tersedia == 1) {
            cout << "1\n";
        } else {
            cout << "0\n";
        }
    }
}

// Menampilkan buku yang sedang dipinjam oleh siswa nomor 007 
void pinjamanSaya(daftarBuku data[], int pinjaman[],
                  int totalPinjam) {

    cout << "\nNomor siswa 007\n";
    cout << "sedang sedang meminjam buku\n";

    //Jikalau yang dipinjam 0 maka akan menampilkan pesan berikut
    if (totalPinjam == 0) {
        cout << "Belum ada buku yang dipinjam.\n";
    } 
    //Jikalau terdapat buku yang sedang dipinjam maka akan menampilkan id buku yang sedang dipinjamnya
    else {
        for (int i = 0; i < totalPinjam; i++) {
            int index = pinjaman[i];

            cout << data[index].id << endl;
        }
    }
}

// Fungsi untuk melakukan peminjaman buku
void pinjamBuku(daftarBuku data[], int jumlahData,
                int pinjaman[], int &totalPinjam) {

    string id;

    // Memeriksa kuota pinjaman siswa jika lebih dari 2 maka tidak akan dapat meminjam kembali
    if (totalPinjam >= 2) {
        cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi.\n";
        return;
    }
    //Jikalau total pinjaman siswa tidak lebih dari 2 maka siswa diminta memasukkan id buku yang akan dipinjamnya
    cout << "Tulis ID buku yang akan dipinjam: ";
    cin >> id;

    // Pengulangan untuk mncari ID buku
    for (int i = 0; i < jumlahData; i++) {

        //Jikalau id buku valid maka program akan melakukan perintah berikut
        if (data[i].id == id) {

            // Jikaau buku yang akan dipinjam tersedia statusnya maka akan di ganti 0 agar tidak ada peminjaman anda di kondisi berikutnya dan total pinjaman siswa akan ditambahkan jumlahnya dan id yang dipinjamnya
            if (data[i].tersedia == 1) {

                data[i].tersedia = 0;
                pinjaman[totalPinjam] = i;
                totalPinjam++;

                cout << "Siswa 007 telah berhasil meminjam buku " << data[i].id << endl;

            } 
            //Jikalau buku yang ingin dipinjam statusnya tidak tersedia maka akan menapilkan pesan berikut
            else {
                cout << "Mohon maaf buku sedang dipinjam.\n";
            }

            return;
        }
    }

    // Jikalau id buku tidak ditemukan/tidak ada di dalam daftar maka akan menampilkan pesan berikut
    cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar.";
}

// Fungsi untuk mengembalikan buku
void kembalikanBuku(daftarBuku data[],
                    int pinjaman[], int &totalPinjam) {

    string id;
    //Jikalau siswa sebelumnya tidak meminjam apapun maka akan menampilkan pesan berikut
    if (totalPinjam == 0) {
        cout << "Anda tidak memiliki pinjaman buku.\n";
        //fungsi void selesai
        return;
    }
    //Jikalau siswa sebelumnya telah memiliki buku yang dipinjamnya maka akan menampilkan pesan berikut untuk mengembalikan buku berdasarkan id buku
    cout << "Tulis ID buku yang akan dikembalikan: ";
    cin >> id;

    // Mencari buku dalam daftar pinjaman siswa
    for (int i = 0; i < totalPinjam; i++) {

        int index = pinjaman[i];

        if (data[index].id == id) {

            // Mengubah status menjadi tersedia
            data[index].tersedia = 1;

            // Menghapus buku dari daftar pinjaman
            for (int j = i; j < totalPinjam - 1; j++) {
                pinjaman[j] = pinjaman[j + 1];
            }
            //Jumlah pinjaman siswa akan dikurangi seiring siswa mengembalikan buku tersebut
            totalPinjam--;
            //Kemudian program akan menampilkan pesan berikut
            cout << "Siswa 007 telah berhasil mengembalikan buku " << data[index].id << endl;
            //fungsi void selesai
            return;
        }
    }
    //Jikalau id buku tidak ada dalam daftar pinjaman siswa maka akan menampilkan pesan berikut
    cout << "Buku tidak ditemukan dalam daftar pinjaman Anda.\n";
}

//Program utama
int main() {
    //jumlahData diinisiasi awal berjumlah 4
    int jumlahData = 4;

    //array daftar buku yang ada di perustakaan yang nantinya akan ditapilkan oleh progrm melalui fungsi void tampilkanDaftarBuku
    daftarBuku data[4] = {
        {"01", "judul1", "pengarang1", "penerbit1", 1},
        {"02", "judul2", "pengarang2", "penerbit2", 0},
        {"03", "judul3", "pengarang3", "penerbit3", 0},
        {"04", "judul4", "pengarang4", "penerbit4", 0}
    };

    //Inisisasi kondisi awal pinjaman siswa 007
    int pinjaman[2] = {1, 3};
    int totalPinjam = 2;

    char pilihanMenu;

    //program akan menampilkan pesan berikut di awal
    cout << "Selamat datang di perpustakaan sekolah!\n";
    //Program akan melakukan perintah do berikut terlebih dahulu
    do {
        //Untuk menampilkan menu yang akan dipilih melalui fungsi void tampilkanMenu sekaligus menampilkan setelah case pada switch case pilihanMenu selesai
        tampilkanMenu();
        cin >> pilihanMenu;
        //kasus pilihan siswa yang akan menjalankan perintah sesuai char yang dipilih
        switch (pilihanMenu) {
            case 'T':
                //Akan melakukan fungsi berikut
                tampilkanDaftarBuku(data, jumlahData);
                break;
            case 'S':
                //Akan melakukan fungsi berikut
                pinjamanSaya(data, pinjaman, totalPinjam);
                break;
            case 'P':
                //Akan melakukan fungsi berikut
                pinjamBuku(data, jumlahData,
                           pinjaman, totalPinjam);
                break;
            case 'K':
                //Akan melakukan fungsi berikut
                kembalikanBuku(data, pinjaman, totalPinjam);
                break;
            case 'L':
                //Akan menampilkan pesan berikut
                cout << "Program ditutup.\n";
                cout << "Terima kasih\n";
                break;
            //defult jika pilihan menu tidak valid
            default:
                cout << "Input tidak ada di pilihan menu\n";
        }

    } 
    // akan berhenti jika siswa memasukkan pilihan menu L
    while (pilihanMenu != 'L');
    //selesaiiiiii
    return 0;
}

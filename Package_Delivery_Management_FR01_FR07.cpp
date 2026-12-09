#include <iostream>
#include <string>
using namespace std;

//Inisialisasi kapasitas queue dan stack
const int MAX_DATA = 100;

//Struct utama untuk menyimpan data paket
struct Package {
    int id;
    string senderName;
    string recipientName;
    string destination;
    double weight;
    long long shippingCost;
    string status;
};

//Node untuk singly linked list
struct Node {
    Package data;
    Node *next;
};

//Queue menggunakan circular array dan hanya menyimpan Package ID
struct Queue {
    int data[MAX_DATA];
    int front;
    int rear;
    int count;
};

//Stack menggunakan array dan hanya menyimpan Package ID
struct Stack {
    int data[MAX_DATA];
    int top;
};

//INPUT DAN VALIDASI

//Memeriksa apakah teks kosong atau hanya berisi spasi/tab
bool teksKosong(const string &teks){
    for (int i = 0; i < (int)teks.length(); i++){
        if (teks[i] != ' ' && teks[i] != '\t'){
            return false;
        }
    }
    return true;
}

//Membaca integer dan menangani input yang bukan angka
int bacaInt(const string &pesan){
    int nilai;

    while (true){
        cout << pesan;
        if (cin >> nilai){
            cin.ignore(10000, '\n');
            return nilai;
        }

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus berupa bilangan bulat!\n";
    }
}

//Membaca bilangan bulat positif
int bacaIntPositif(const string &pesan){
    int nilai;

    do {
        nilai = bacaInt(pesan);
        if (nilai <= 0){
            cout << "Nilai harus lebih dari nol!\n";
        }
    } while (nilai <= 0);

    return nilai;
}

//Membaca long long dan menangani input yang bukan angka.
long long bacaLongLong(const string &pesan){
    long long nilai;

    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(10000, '\n');
            return nilai;
        }

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus berupa angka!\n";
    }
}

// Membaca biaya pengiriman yang harus positif.
long long bacaBiayaPositif(const string &pesan){
    long long nilai;

    do {
        nilai = bacaLongLong(pesan);
        if (nilai <= 0) {
            cout << "Biaya pengiriman harus lebih dari nol!\n";
        }
    } while (nilai <= 0);

    return nilai;
}

//Membaca berat paket yang harus positif
double bacaBeratPositif(const string &pesan){
    double nilai;

    do {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(10000, '\n');
            if (nilai > 0) {
                return nilai;
            }
            cout << "Berat harus lebih dari nol!\n";
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Berat harus berupa angka!\n";
        }
    } while (true);
}

//Membaca teks yang tidak boleh kosong
string bacaTeks(const string &pesan){
    string teks;

    do {
        cout << pesan;
        getline(cin, teks);
        if (teksKosong(teks)) {
            cout << "Data tidak boleh kosong!\n";
        }
    } while (teksKosong(teks));

    return teks;
}

//LINKED LIST

//Mencari paket berdasarkan ID pada linked list
Node *cariPaket(Node *head, int id){
    Node *bantu = head;

    while (bantu != nullptr) {
        if (bantu->data.id == id){
            return bantu;
        }
        bantu = bantu->next;
    }

    return nullptr;
}

//Menampilkan detail satu paket
void tampilkanDetailPaket(const Package &paket){
    cout << "Package ID     : " << paket.id << endl;
    cout << "Sender Name    : " << paket.senderName << endl;
    cout << "Recipient Name : " << paket.recipientName << endl;
    cout << "Destination    : " << paket.destination << endl;
    cout << "Weight         : " << paket.weight << " kg" << endl;
    cout << "Shipping Cost  : Rp" << paket.shippingCost << endl;
    cout << "Status         : " << paket.status << endl;
}

//FR1: Menambahkan paket baru ke bagian akhir linked list
void tambahPaket(Node *&head){
    Package paketBaru;

    cout << "\n===== TAMBAH PAKET BARU =====\n";

    paketBaru.id = bacaIntPositif("Masukkan Package ID: ");

    //BR1: ID harus unik dan tidak dapat diubah
    if (cariPaket(head, paketBaru.id) != nullptr) {
        cout << "Paket gagal ditambahkan. Package ID sudah digunakan!\n";
        return;
    }

    paketBaru.senderName = bacaTeks("Masukkan Sender Name: ");
    paketBaru.recipientName = bacaTeks("Masukkan Recipient Name: ");
    paketBaru.destination = bacaTeks("Masukkan Destination: ");
    paketBaru.weight = bacaBeratPositif("Masukkan Weight (kg): ");
    paketBaru.shippingCost = bacaBiayaPositif("Masukkan Shipping Cost (Rp): ");

    //BR2: Setiap paket baru berstatus PENDING
    paketBaru.status = "PENDING";

    Node *nodeBaru = new Node;
    nodeBaru->data = paketBaru;
    nodeBaru->next = nullptr;

    if (head == nullptr){
        head = nodeBaru;
    } else {
        Node *bantu = head;
        while (bantu->next != nullptr){
            bantu = bantu->next;
        }
        bantu->next = nodeBaru;
    }

    cout << "\nPaket berhasil ditambahkan!\n";
}

//FR2: Menampilkan seluruh paket yang tersimpan pada linked list
void tampilkanSemuaPaket(Node *head){
    if (head == nullptr) {
        cout << "\nBelum ada data paket.\n";
        return;
    }

    cout << "\n===== DAFTAR SELURUH PAKET =====\n";

    Node *bantu = head;
    int nomor = 1;

    while (bantu != nullptr){
        cout << "\n----- Paket " << nomor << " -----\n";
        tampilkanDetailPaket(bantu->data);
        bantu = bantu->next;
        nomor++;
    }
}

//FR3: Mengubah data paket yang statusnya masih PENDING
//Package ID tidak diubah karena bersifat unik dan tetap (BR1)
void ubahPaket(Node *head) {
    if (head == nullptr) {
        cout << "\nBelum ada data paket yang dapat diubah.\n";
        return;
    }

    cout << "\n===== UBAH DATA PAKET =====\n";
    int id = bacaIntPositif("Masukkan Package ID yang akan diubah: ");

    Node *target = cariPaket(head, id);

    if (target == nullptr){
        cout << "Paket dengan ID tersebut tidak ditemukan!\n";
        return;
    }

    //BR3: Hanya paket berstatus PENDING yang boleh diubah
    if (target->data.status != "PENDING"){
        cout << "Paket tidak dapat diubah karena statusnya bukan PENDING.\n";
        return;
    }
    //untuk masukin data yang mau diubah
    int pil_men;
    do {
        cout << "1. Ubah semua data" << endl;
        cout << "2. Ubah salah satu data" << endl;
        pil_men = bacaInt("Pilihan: ");
    }while(pil_men != 1 && pil_men != 2);

    if (pil_men == 1){
        cout << "\nMasukkan data paket yang baru.\n";
        target->data.senderName = bacaTeks("Sender Name baru: ");
        target->data.recipientName = bacaTeks("Recipient Name baru: ");
        target->data.destination = bacaTeks("Destination baru: ");
        target->data.weight = bacaBeratPositif("Weight baru (kg): ");
        target->data.shippingCost = bacaBiayaPositif("Shipping Cost baru (Rp): ");

        cout << "Data paket berhasil diubah!\n";
    } else {
        int pil_stu;
        do {
            cout << "Data mana yang ingin diubah" << endl;
            cout << "1. Sender Name" << endl;
            cout << "2. Recipient Name" << endl;
            cout << "3. Destination" << endl;
            cout << "4. Weight" << endl;
            cout << "5. Shipping Cost" << endl;
            pil_stu = bacaInt("Pilihan: ");
        }while (pil_stu < 1 || pil_stu > 5);
        
        switch (pil_stu) {
            case 1:
                target->data.senderName = bacaTeks("Sender Name baru: ");
                break;
            case 2:
                target->data.recipientName = bacaTeks("Recipient Name baru: ");
                break;
            case 3:
                target->data.destination = bacaTeks("Destination baru: ");
                break;
            case 4:
                target->data.weight = bacaBeratPositif("Weight baru (kg): ");
                break;
            case 5:
                target->data.shippingCost = bacaBiayaPositif("Shipping Cost baru (Rp): ");
                break;
        }
        cout << "Data paket berhasil diubah!\n";
    }
    

    
}
//haihai
//FR4: Menghapus paket yang statusnya masih PENDING
void hapusPaket(Node *&head){
    if (head == nullptr){
        cout << "\nBelum ada data paket yang dapat dihapus.\n";
        return;
    }

    cout << "\n===== HAPUS PAKET =====\n";
    int id = bacaIntPositif("Masukkan Package ID yang akan dihapus: ");

    Node *sebelumnya = nullptr;
    Node *bantu = head;

    while (bantu != nullptr && bantu->data.id != id){
        sebelumnya = bantu;
        bantu = bantu->next;
    }

    if (bantu == nullptr){
        cout << "Paket dengan ID tersebut tidak ditemukan!\n";
        return;
    }

    //BR3: Hanya paket berstatus PENDING yang boleh dihapus
    if (bantu->data.status != "PENDING"){
        cout << "Paket tidak dapat dihapus karena statusnya bukan PENDING.\n";
        return;
    }

    //Menghapus node dari awal atau bagian tengah/akhir linked list
    if (sebelumnya == nullptr){
        head = bantu->next;
    } else{
        sebelumnya->next = bantu->next;
    }

    delete bantu;
    cout << "Paket berhasil dihapus!\n";
}

//FR5: Mencari paket berdasarkan Package ID
void cariDanTampilkanPaket(Node *head){
    if (head == nullptr){
        cout << "\nBelum ada data paket untuk dicari.\n";
        return;
    }

    cout << "\n===== CARI PAKET =====\n";
    int id = bacaIntPositif("Masukkan Package ID yang dicari: ");

    Node *hasil = cariPaket(head, id);

    if (hasil == nullptr){
        cout << "Paket dengan ID " << id << " tidak ditemukan.\n";
    } else{
        cout << "\nPaket ditemukan:\n";
        tampilkanDetailPaket(hasil->data);
    }
}

//Menghapus seluruh node sebelum program selesai
void hapusSemuaPaket(Node *&head){
    while (head != nullptr){
        Node *hapus = head;
        head = head->next;
        delete hapus;
    }
}

//QUEUE

void inisialisasiQueue(Queue &antrean){
    antrean.front = 0;
    antrean.rear = -1;
    antrean.count = 0;
}

bool queueKosong(const Queue &antrean){
    return antrean.count == 0;
}

bool queuePenuh(const Queue &antrean){
    return antrean.count == MAX_DATA;
}

//Menambahkan ID ke belakang circular queue
bool enqueue(Queue &antrean, int id){
    if (queuePenuh(antrean)) {
        return false;
    }

    antrean.rear = (antrean.rear+1) % MAX_DATA;
    antrean.data[antrean.rear] = id;
    antrean.count++;
    return true;
}

//Melihat ID paling depan tanpa menghapusnya
bool lihatFrontQueue(const Queue &antrean, int &id){
    if (queueKosong(antrean)){
        return false;
    }

    id = antrean.data[antrean.front];
    return true;
}

//Menghapus dan mengambil ID paling depan dari queue
bool dequeue(Queue &antrean, int &id){
    if (queueKosong(antrean)) {
        return false;
    }

    id = antrean.data[antrean.front];
    antrean.front = (antrean.front + 1) % MAX_DATA;
    antrean.count--;

    if (antrean.count == 0){
        antrean.front = 0;
        antrean.rear = -1;
    }

    return true;
}

//STACK

void inisialisasiStack(Stack &riwayat){
    riwayat.top = -1;
}

bool stackPenuh(const Stack &riwayat){
    return riwayat.top == MAX_DATA - 1;
}

//Menambahkan ID paket yang selesai diproses ke stack
bool pushStack(Stack &riwayat, int id){
    if (stackPenuh(riwayat)) {
        return false;
    }

    riwayat.top++;
    riwayat.data[riwayat.top] = id;
    return true;
}

//FR6: Memasukkan paket berstatus PENDING ke belakang antrean
void masukkanKeAntrean(Node *head, Queue &antrean){
    //BR10: Jika penuh, tolak sebelum mengubah status atau struktur lain
    if (queuePenuh(antrean)) {
        cout << "Antrean penuh. Paket tidak dapat dimasukkan.\n";
        return;
    }

    if (head == nullptr){
        cout << "Belum ada data paket. Tambahkan paket terlebih dahulu.\n";
        return;
    }

    cout << "\n==== MASUKKAN PAKET KE ANTREAN ====\n";
    int id = bacaIntPositif("Masukkan Package ID: ");

    Node *target = cariPaket(head, id);

    if (target == nullptr){
        cout << "Paket dengan ID tersebut tidak ditemukan!\n";
        return;
    }

    //BR4: Hanya paket PENDING yang boleh masuk antrean
    if (target->data.status != "PENDING"){
        cout << "Paket tidak dapat diantrekan karena statusnya bukan PENDING.\n";
        return;
    }

    if (enqueue(antrean, id)){
        //Status diubah setelah ID berhasil masuk ke queue
        target->data.status = "QUEUED";
        cout << "Paket ID " << id << " berhasil dimasukkan ke antrean.\n";
        cout << "Status paket berubah menjadi QUEUED.\n";
    } else {
        //Pengaman tambahan; status tidak berubah jika enqueue gagal
        cout << "Antrean penuh. Paket tidak dapat dimasukkan.\n";
    }
}

//FR7: Memproses satu paket terdepan sesuai FIFO hingga COMPLETED
void prosesPaketBerikutnya(Node *head, Queue &antrean, Stack &riwayat){
    if (queueKosong(antrean)){
        cout << "Antrean kosong. Tidak ada paket untuk diproses.\n";
        return;
    }

    //BR10: Stack harus tersedia sebelum paket dikeluarkan dari queue
    //Dengan demikian, kegagalan push tidak mengubah queue maupun status
    if (stackPenuh(riwayat)){
        cout << "Stack riwayat penuh. Paket tidak dapat diproses.\n";
        return;
    }

    int idDepan;
    if (!lihatFrontQueue(antrean, idDepan)) {
        cout << "Antrean kosong. Tidak ada paket untuk diproses.\n";
        return;
    }

    Node *target = cariPaket(head, idDepan);

    //Pemeriksaan konsistensi antara queue dan linked list
    if (target == nullptr) {
        cout << "Data paket pada antrean tidak ditemukan. Proses dibatalkan.\n";
        return;
    }

    if (target->data.status != "QUEUED"){
        cout << "Status paket tidak sesuai. Proses dibatalkan.\n";
        return;
    }

    //Push dilakukan setelah semua validasi dan sebelum dequeue
    //Jika push berhasil, dequeue pada queue yang tidak kosong pasti berhasil.
    if (!pushStack(riwayat, idDepan)){
        cout << "Stack riwayat penuh. Paket tidak dapat diproses.\n";
        return;
    }

    int idDiproses;
    dequeue(antrean, idDiproses);

    //BR5: Paket yang diproses berubah menjadi COMPLETED
    target->data.status = "COMPLETED";

    cout << "\nPaket berhasil diproses hingga selesai!\n";
    tampilkanDetailPaket(target->data);
    cout << "ID paket telah disimpan ke stack riwayat.\n";
}

//MENU UTAMA

void tampilkanMenu(){
    cout << "\n==============================================\n";
    cout << "       PACKAGE DELIVERY MANAGEMENT SYSTEM    \n";
    cout << "-----------------------------------------------\n";
    cout << "1. Menambahkan paket baru\n";
    cout << "2. Menampilkan seluruh paket\n";
    cout << "3. Mengubah paket berstatus PENDING\n";
    cout << "4. Menghapus paket berstatus PENDING\n";
    cout << "5. Mencari paket berdasarkan ID\n";
    cout << "6. Memasukkan paket ke antrean\n";
    cout << "7. Memproses paket berikutnya\n";
    cout << "0. Keluar\n";
    cout << "==============================================\n";
}

int main(){
    Node *head = nullptr;

    Queue antrean;
    Stack riwayat;

    inisialisasiQueue(antrean);
    inisialisasiStack(riwayat);

    int pilihan;

    do {
        tampilkanMenu();
        pilihan = bacaInt("Pilih menu: ");

        switch (pilihan) {
            case 1:
                tambahPaket(head);
                break;

            case 2:
                tampilkanSemuaPaket(head);
                break;

            case 3:
                ubahPaket(head);
                break;

            case 4:
                hapusPaket(head);
                break;

            case 5:
                cariDanTampilkanPaket(head);
                break;

            case 6:
                masukkanKeAntrean(head, antrean);
                break;

            case 7:
                prosesPaketBerikutnya(head, antrean, riwayat);
                break;

            case 0:
                cout << "Program Package Delivery Management System selesai.\n";
                break;

            default:
                cout << "Pilihan menu tidak tersedia. Masukkan pilihan 0-7.\n";
        }
    } while (pilihan != 0);

    hapusSemuaPaket(head);
    return 0;
}

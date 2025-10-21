#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Node {
    int kode;               
    string nama;            
    int stok;               
    Node* left;
    Node* right;

    Node(int k, string n, int s) : kode(k), nama(n), stok(s), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int kode, string nama, int stok) {
    if (!root) 
        return new Node(kode, nama, stok);
    if (kode < root->kode)
        root->left = insertNode(root->left, kode, nama, stok);
    else if (kode > root->kode)
        root->right = insertNode(root->right, kode, nama, stok);
    else
        cout << "Kode barang sudah ada!\n";
    return root;
}

Node* findMin(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int kode) {
    if (!root) return nullptr;

    if (kode < root->kode)
        root->left = deleteNode(root->left, kode);
    else if (kode > root->kode)
        root->right = deleteNode(root->right, kode);
    else {
   
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        } else if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            Node* succ = findMin(root->right);
            root->kode = succ->kode;
            root->nama = succ->nama;
            root->stok = succ->stok;
            root->right = deleteNode(root->right, succ->kode);
        }
    }
    return root;
}

void levelOrder(Node* root) {
    if (!root) {
        cout << "Tidak ada data barang.\n";
        return;
    }
    queue<Node*> q;
    q.push(root);
    cout << "\n=== Daftar Barang (Level Order) ===\n";
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        cout << "Kode: " << cur->kode << " | Nama: " << cur->nama << " | Stok: " << cur->stok << "\n";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}

Node* search(Node* root, int kode) {
    if (!root || root->kode == kode)
        return root;
    if (kode < root->kode)
        return search(root->left, kode);
    return search(root->right, kode);
}

void cariStok(Node* root, Node*& minNode, Node*& maxNode) {
    if (!root) return;
    if (!minNode || root->stok < minNode->stok)
        minNode = root;
    if (!maxNode || root->stok > maxNode->stok)
        maxNode = root;
    cariStok(root->left, minNode, maxNode);
    cariStok(root->right, minNode, maxNode);
}

int main() {
    Node* root = nullptr;
    int pilihan;

    do {
        cout << "\n=== SISTEM STOK BARANG TOKO ===\n";
        cout << "1. Tambah Barang\n";
        cout << "2. Hapus Barang\n";
        cout << "3. Tampilkan Semua Barang\n";
        cout << "4. Cari Barang Berdasarkan Kode\n";
        cout << "5. Tampilkan Barang dengan Stok Tertinggi & Terendah\n";
        cout << "6. Keluar\n";
        cout << "Pilih: ";
        cin >> pilihan;

        if (pilihan == 1) {
            int kode, stok;
            string nama;
            cout << "Masukkan kode barang: "; cin >> kode;
            cin.ignore();
            cout << "Masukkan nama barang: "; getline(cin, nama);
            cout << "Masukkan jumlah stok: "; cin >> stok;
            root = insertNode(root, kode, nama, stok);
        } 
        else if (pilihan == 2) {
            int kode;
            cout << "Masukkan kode barang yang ingin dihapus: ";
            cin >> kode;
            root = deleteNode(root, kode);
            cout << "Barang berhasil dihapus\n";
        } 
        else if (pilihan == 3) {
            levelOrder(root);
        } 
        else if (pilihan == 4) {
            int kode;
            cout << "Masukkan kode barang yang ingin dicari: ";
            cin >> kode;
            Node* hasil = search(root, kode);
            if (hasil)
                cout << "Ditemukan → Kode: " << hasil->kode << ", Nama: " << hasil->nama << ", Stok: " << hasil->stok << "\n";
            else
                cout << "Barang dengan kode tersebut tidak ditemukan.\n";
        } 
        else if (pilihan == 5) {
            Node* minNode = nullptr;
            Node* maxNode = nullptr;
            cariStok(root, minNode, maxNode);
            if (minNode && maxNode) {
                cout << "\nBarang dengan stok TERENDAH: " << minNode->nama << " (" << minNode->stok << ")\n";
                cout << "Barang dengan stok TERTINGGI: " << maxNode->nama << " (" << maxNode->stok << ")\n";
            } else {
                cout << "Data barang kosong.\n";
            }
        }

    } while (pilihan != 6);

    cout << "\nProgram selesai.\n";
    return 0;
}
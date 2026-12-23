// CAY AVL - viet theo kieu struct + typedef giong bai BST
// Chien luoc: bien doi de tri (xoay de cay can bang lai)
// Chi dung 1 thu vien: <iostream>
// Phan thuc nghiem them o cuoi file dung them: vector, string, algorithm, chrono, fstream, cstdlib.

// =====================================================================
// 1. THU VIEN
// =====================================================================
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <direct.h>
#include <wchar.h>
#else
#include <sys/stat.h>
#endif
using namespace std;

// =====================================================================
// 2. CODE CAY AVL (code goc, khong chinh sua)
// =====================================================================
struct Node {
    int data;
    int height;         // chieu cao luu san trong node (la = 1, rong = 0)
    Node* left;
    Node* right;
};

typedef Node* Tree;

void init(Tree& T) {
    T = NULL;
}


Node* createNode(int x) {
    Node* p = new Node;
    p->data = x;
    p->height = 1;
    p->left = NULL;
    p->right = NULL;
    return p;
}


// Doc chieu cao da luu: O(1)
int getHeight(Tree T) {
    if (T == NULL)
        return 0;
    return T->height;
}

// Tinh lai chieu cao tu hai con
void updateHeight(Tree T) {
    int l = getHeight(T->left);
    int r = getHeight(T->right);
    T->height = 1 + (l > r ? l : r);
}

// He so can bang (BF) = cao trai - cao phai; can bang khi BF thuoc {-1, 0, 1}
int getBalance(Tree T) {
    if (T == NULL)
        return 0;
    return getHeight(T->left) - getHeight(T->right);
}


// Xoay phai - xu ly lech Trai-Trai (LL)
Tree rightRotate(Tree y) {
    Tree x = y->left;
    Tree T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);    // y da xuong duoi nen cap nhat truoc
    updateHeight(x);
    return x;
}

// Xoay trai - xu ly lech Phai-Phai (RR)
Tree leftRotate(Tree x) {
    Tree y = x->right;
    Tree T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);    // x da xuong duoi nen cap nhat truoc
    updateHeight(y);
    return y;
}

// Can bang lai mot node (4 truong hop: LL, LR, RR, RL)
Tree rebalance(Tree T) {
    updateHeight(T);
    int bf = getBalance(T);

    if (bf > 1) {                           // lech trai
        if (getBalance(T->left) < 0)        // LR: xoay trai con truoc
            T->left = leftRotate(T->left);
        return rightRotate(T);              // LL
    }

    if (bf < -1) {                          // lech phai
        if (getBalance(T->right) > 0)       // RL: xoay phai con truoc
            T->right = rightRotate(T->right);
        return leftRotate(T);               // RR
    }

    return T;
}


Node* find(Tree T, int x) {
    if (T == NULL)
        return NULL;

    if (T->data == x)
        return T;

    if (x < T->data)
        return find(T->left, x);
    else
        return find(T->right, x);
}


Tree insert(Tree T, int x) {
    if (T == NULL)
        return createNode(x);

    if (x < T->data)
        T->left = insert(T->left, x);
    else if (x > T->data)
        T->right = insert(T->right, x);
    else
        return T;                           // khoa trung thi bo qua

    return rebalance(T);
}


Tree findMin(Tree T) {
    while (T->left != NULL)
        T = T->left;

    return T;
}


Tree deleteNode(Tree T, int x) {
    if (T == NULL)
        return NULL;

    if (x < T->data)
        T->left = deleteNode(T->left, x);

    else if (x > T->data)
        T->right = deleteNode(T->right, x);

    else {
        if (T->left == NULL) {
            Tree temp = T->right;
            delete T;
            return temp;
        }

        else if (T->right == NULL) {
            Tree temp = T->left;
            delete T;
            return temp;
        }

        Tree temp = findMin(T->right);
        T->data = temp->data;
        T->right = deleteNode(T->right, temp->data);
    }

    return rebalance(T);
}


// Duyet giua (LNR) - in ra day tang
void inorder(Tree T) {
    if (T != NULL) {
        inorder(T->left);
        cout << T->data << " ";
        inorder(T->right);
    }
}


// Kiem tra: moi node co BF thuoc {-1,0,1} va chieu cao luu dung
bool isValid(Tree T) {
    if (T == NULL)
        return true;

    int l = getHeight(T->left);
    int r = getHeight(T->right);
    int h = 1 + (l > r ? l : r);

    if (T->height != h)
        return false;

    if (l - r > 1 || r - l > 1)
        return false;

    return isValid(T->left) && isValid(T->right);
}


// Giai phong ca cay
void clear(Tree T) {
    if (T != NULL) {
        clear(T->left);
        clear(T->right);
        delete T;
    }
}

// =====================================================================
// 3. PHAN THEM VAO: THUC NGHIEM (do thoi gian + chieu cao, ghi ketqua.csv)
// =====================================================================
// Thu muc chua du lieu thuc nghiem (tu tao neu chua co), tinh tu thu muc chua file .cpp
// Ten thu muc "Dữ liệu thực nghiệm" co dau: viet bang ma \u de khong phu thuoc kieu ma hoa cua file .cpp
#ifdef _WIN32
const wchar_t* THU_MUC_DU_LIEU = L"..\\..\\D\u1eef li\u1ec7u th\u1ef1c nghi\u1ec7m";
const wchar_t* FILE_KET_QUA    = L"..\\..\\D\u1eef li\u1ec7u th\u1ef1c nghi\u1ec7m\\ketqua.csv";
void taoThuMuc() { _wmkdir(THU_MUC_DU_LIEU); }
void inDuongDan() {              // in duong dan day du cua file vua ghi
    wchar_t full[4096];
    if (_wfullpath(full, FILE_KET_QUA, 4096)) {
        cout << "Da ghi them vao: " << flush;
        DWORD w;
        WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), full, (DWORD)wcslen(full), &w, NULL);
        cout << endl;
    }
}
#else
const char* THU_MUC_DU_LIEU = "../../D\u1eef li\u1ec7u th\u1ef1c nghi\u1ec7m";
const char* FILE_KET_QUA    = "../../D\u1eef li\u1ec7u th\u1ef1c nghi\u1ec7m/ketqua.csv";
void taoThuMuc() { mkdir(THU_MUC_DU_LIEU, 0755); }
void inDuongDan() {
    char full[4096];
    if (realpath(FILE_KET_QUA, full)) cout << "Da ghi them vao: " << full << endl;
}
#endif

// ---------------------------------------------------------------------
// THUC NGHIEM: chen n khoa, tim lai n khoa, do thoi gian + chieu cao (chay 3 lan), ghi them vao ketqua.csv
// ---------------------------------------------------------------------
template <class F>
double measureUs(F f) {
    auto t0 = chrono::steady_clock::now();
    f();
    auto t1 = chrono::steady_clock::now();
    return chrono::duration<double, micro>(t1 - t0).count();
}

void chayThucNghiem(vector<int>& a);

// Tu sinh du lieu: nhap n va chon bo, chuong trinh tu tao cac khoa 1..n
void tuSinh() {
    int n, bo;
    cout << "Nhap n (so khoa): ";
    cin >> n;
    cout << "Chon bo (1 = ngau nhien, 2 = tang dan): ";
    cin >> bo;
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = i + 1;
    if (bo == 1) shuffle(a.begin(), a.end(), mt19937(2026 + n));
    chayThucNghiem(a);
}

void chayThucNghiem(vector<int>& a) {
    const int SO_LAN_CHAY = 1;
    int n = (int)a.size();
    bool tang = is_sorted(a.begin(), a.end());
    string loai = tang ? "increasing" : "random";
    vector<int> q = a;                           // thu tu tim kiem: ngau nhien, co dinh
    shuffle(q.begin(), q.end(), mt19937(2026 + 99));

    bool coSan = false;
    {
        taoThuMuc();
        ifstream kt(FILE_KET_QUA);
        coSan = kt.good() && kt.peek() != ifstream::traits_type::eof();
    }
    ofstream out(FILE_KET_QUA, ios::app);
    if (!coSan)
        out << "tree,dataset,n,total_ms,height\n";
    cout << fixed << setprecision(2);            // thoi gian lay 2 so sau dau cham
    out << fixed << setprecision(2);
    for (int run = 1; run <= SO_LAN_CHAY; run++) {
        Tree T;
        init(T);
        double chenMs = measureUs([&] { for (int x : a) T = insert(T, x); }) / 1000.0;
        int cao = getHeight(T);
        double timMs = measureUs([&] {
            int dem = 0;
            for (int x : q) if (find(T, x)) dem++;
            if (dem < 0) cout << dem;
        }) / 1000.0;
        clear(T);
        out << "AVL," << loai << "," << n << "," << (chenMs + timMs) << "," << cao << "\n";
        cout << "n = " << n << " (" << loai << "): chen " << chenMs << " ms, tim " << timMs
             << " ms, THOI GIAN TONG " << (chenMs + timMs) << " ms, chieu cao " << cao << endl;
    }
    out.close();
    inDuongDan();
}

int main() {
    cout << "===== AVL: THUC NGHIEM TU SINH DU LIEU =====\n";
    int tiep = 1;
    while (tiep == 1) {
        tuSinh();
        cout << "\nChay tiep? (1 = co, 0 = thoat): ";
        if (!(cin >> tiep)) break;
    }
    return 0;
}

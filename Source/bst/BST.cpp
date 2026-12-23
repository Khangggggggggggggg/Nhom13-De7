#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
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

struct Node {
    int data;
    Node* left;
    Node* right;
};

typedef Node* Tree;

// init: khoi tao cay rong
void init(Tree& T) {
    T = NULL;
}


// createNode: tao mot node moi
Node* createNode(int x) {
    Node* p = new Node;
    p->data = x;
    p->left = NULL;
    p->right = NULL;
    return p;
}


// find: tim khoa x, tra ve node hoac NULL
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


// insert: chen khoa x (khoa trung thi bo qua)
Tree insert(Tree T, int x) {
    if (T == NULL)
        return createNode(x);

    if (x < T->data)
        T->left = insert(T->left, x);
    else if (x > T->data)
        T->right = insert(T->right, x);

    return T;
}


// findMin: node nho nhat cua cay
Tree findMin(Tree T) {
    while (T->left != NULL)
        T = T->left;

    return T;
}

// erase: xoa node
Tree erase(Tree T, int x) {
    if (T == NULL)
        return NULL;

    if (x < T->data)
        T->left = erase(T->left, x);

    else if (x > T->data)
        T->right = erase(T->right, x);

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
        T->right = erase(T->right, temp->data);
    }

    return T;
}

// preorder: duyet truoc (NLR)
void preorder(Tree T) {
    if (T != NULL) {
        cout << T->data << " ";
        preorder(T->left);
        preorder(T->right);
    }
}

// inorder: duyet giua (LNR)
void inorder(Tree T) {
    if (T != NULL) {
        inorder(T->left);
        cout << T->data << " ";
        inorder(T->right);
    }
}

// postorder: duyet sau (LRN)
void postorder(Tree T) {
    if (T != NULL) {
        postorder(T->left);
        postorder(T->right);
        cout << T->data << " ";
    }
}

// levelOrder: duyet theo muc
void levelOrder(Tree T) {
    if (T == NULL)
        return;

    queue<Node*> Q;
    Q.push(T);

    while (!Q.empty()) {
        Node* p = Q.front();
        Q.pop();

        cout << p->data << " ";

        if (p->left != NULL)
            Q.push(p->left);

        if (p->right != NULL)
            Q.push(p->right);
    }
}

// =====================================================================
//       THUC NGHIEM (do thoi gian + chieu cao, ghi ketqua.csv)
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

// ---- THEM RIENG cho thuc nghiem va test (code cay o tren giu nguyen, khong sua) ----
// Ban insert de quy cua cay se TRAN BO NHO NGAN XEP khi cay thanh duong thang (du lieu tang dan, n lon),
// nen thuc nghiem dung ban lap (khong de quy) cho cung y tuong.
Tree insertLap(Tree T, int x) {
    Node* p = createNode(x);
    if (T == NULL)
        return p;
    Node* cur = T;
    while (true) {
        if (x < cur->data) {
            if (cur->left == NULL) { cur->left = p; break; }
            cur = cur->left;
        }
        else if (x > cur->data) {
            if (cur->right == NULL) { cur->right = p; break; }
            cur = cur->right;
        }
        else { delete p; break; }
    }
    return T;
}

Node* findLap(Tree T, int x) {   // tim khoa x khong de quy (cung y tuong ham find), tranh tran stack khi cay thanh duong thang
    while (T != NULL && T->data != x)
        T = (x < T->data) ? T->left : T->right;
    return T;
}

int heightLap(Tree T) {          // chieu cao theo muc, khong de quy (cay rong = 0)
    if (T == NULL) return 0;
    vector<Node*> cur, nxt;
    cur.push_back(T);
    int h = 0;
    while (!cur.empty()) {
        h++;
        nxt.clear();
        for (Node* p : cur) {
            if (p->left) nxt.push_back(p->left);
            if (p->right) nxt.push_back(p->right);
        }
        cur.swap(nxt);
    }
    return h;
}

void clearLap(Tree T) {          // giai phong ca cay, khong de quy
    vector<Node*> st;
    if (T) st.push_back(T);
    while (!st.empty()) {
        Node* p = st.back(); st.pop_back();
        if (p->left) st.push_back(p->left);
        if (p->right) st.push_back(p->right);
        delete p;
    }
}

// measureUs: do thoi gian chay cua mot doan lenh, don vi micro giay (us)
template <class F>
double measureUs(F f) {
    auto t0 = chrono::steady_clock::now();
    f();
    auto t1 = chrono::steady_clock::now();
    return chrono::duration<double, micro>(t1 - t0).count();
}

// ---------------------------------------------------------------------
// THUC NGHIEM: chen n khoa, tim lai n khoa, do thoi gian + chieu cao (chay 3 lan), ghi them vao ketqua.csv
// ---------------------------------------------------------------------
const int SO_LAN_CHAY = 1;                       // moi muc chay 1 lan
const int SEED = 2026;                           // hat giong co dinh

// Du lieu tang dan lam BST thanh duong thang: chen va tim deu O(n^2), n lon chay rat lau.
// Tu n > N_CANH_BAO tro len chuong trinh bao thoi gian du kien, hoi xac nhan, va chi chay 1 lan (do that, chen va tim du n khoa).
const int N_CANH_BAO = 50000;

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
    if (bo == 1) shuffle(a.begin(), a.end(), mt19937(SEED + n));
    chayThucNghiem(a);
}

void chayThucNghiem(vector<int>& a) {
    int n = (int)a.size();
    bool tang = is_sorted(a.begin(), a.end());
    bool daSapXep = tang;
    string loai = tang ? "increasing" : "random";
    int soLan = SO_LAN_CHAY;
    if (daSapXep && n > N_CANH_BAO) {
        double giay = 2.0e-9 * (double)n * (double)n;   // du kien cho 1 lan (chen + tim du n khoa), may nhanh
        cout << "CANH BAO: BST voi du lieu tang dan, n=" << n << " la O(n^2).\n"
             << "Du kien khoang " << (giay < 120 ? (int)giay : (int)(giay / 60)) << (giay < 120 ? " giay" : " phut")
             << " cho 1 lan chay (may yeu co the cham hon 2-3 lan).\n"
             << "Van chay? (1 = co, 0 = bo qua): ";
        int dongY = 0;
        cin >> dongY;
        if (dongY != 1) {
            cout << "Bo qua BST, " << loai << ", n=" << n << "\n";
            return;
        }
        soLan = 1;
    }
    vector<int> q = a;                           // thu tu tim kiem: ngau nhien, co dinh
    shuffle(q.begin(), q.end(), mt19937(SEED + 99));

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
    for (int run = 1; run <= soLan; run++) {
        
        Tree T;
        T = NULL;
        double chenMs = measureUs([&] { for (int x : a) T = insertLap(T, x); }) / 1000.0;
        int cao = heightLap(T);
        double timMs = measureUs([&] {
            int dem = 0;
            for (int x : q) if (findLap(T, x) != NULL) dem++;
            if (dem < 0) cout << dem;          // tranh trinh bien dich bo di vong lap
        }) / 1000.0;
        clearLap(T);
        out << "BST," << loai << "," << n << "," << (chenMs + timMs) << "," << cao << "\n";
        cout << "n = " << n << " (" << loai << "): chen " << chenMs << " ms, tim " << timMs
             << " ms, THOI GIAN TONG " << (chenMs + timMs) << " ms, chieu cao " << cao << endl;
    }
    out.close();
    inDuongDan();
}

int main() {
    cout << "===== BST: THUC NGHIEM TU SINH DU LIEU =====\n";
    int tiep = 1;
    while (tiep == 1) {
        tuSinh();
        cout << "\nChay tiep? (1 = co, 0 = thoat): ";
        if (!(cin >> tiep)) break;
    }
    return 0;
}

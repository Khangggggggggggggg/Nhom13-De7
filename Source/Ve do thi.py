# Ve do thi tu ketqua.csv (do 3 chuong trinh C++ ghi ra).
# Cach chay:  python "Ve do thi.py"      (can cai: pip install matplotlib)
# Ket qua: 2 anh PNG trong "Dữ liệu thực nghiệm/hinh/":
#   thoi_gian_increasing.png  (du lieu tang dan)
#   thoi_gian_random.png      (du lieu ngau nhien)
# Moi anh: cot ngang = thoi gian trung binh (chen + tim, ms), cot doc = so nut n.
# Mau theo den giao thong: BST do, AVL vang, Treap xanh. Ngoai ra ghi tongket.csv.
import csv
import math
import os
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

# ======================================================================
# 1. CAU HINH
# ======================================================================
THU_MUC = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "Dữ liệu thực nghiệm")
HINH = os.path.join(THU_MUC, "hinh")

CAY = ("BST", "AVL", "Treap")
MAU = {"BST": "#d32f2f", "AVL": "#fbc02d", "Treap": "#2e7d32"}   # do, vang, xanh
DAU = {"BST": "o", "AVL": "s", "Treap": "^"}
TEN_BO = {"increasing": "tăng dần", "random": "ngẫu nhiên"}


# ======================================================================
# 2. DOC DU LIEU VA TINH TRUNG BINH
# ======================================================================
def doc_du_lieu():
    """Doc ketqua.csv (cot: tree, dataset, n, total_ms, height).
    Tra ve {(cay, bo, n): thoi gian tong (ms)}. Neu cung (cay, bo, n) duoc chay nhieu lan
    thi lay trung binh cac lan do."""
    lan = defaultdict(list)
    with open(os.path.join(THU_MUC, "ketqua.csv"), encoding="utf8") as f:
        for r in csv.DictReader(f):
            if int(r["n"]) <= 1:
                continue
            lan[(r["tree"], r["dataset"], int(r["n"]))].append(float(r["total_ms"]))
    return {k: trung_binh(v) for k, v in lan.items()}


def trung_binh(v):
    return sum(v) / len(v)


def ghi_tong_ket(data):
    with open(os.path.join(THU_MUC, "tongket.csv"), "w", newline="", encoding="utf8") as f:
        w = csv.writer(f)
        w.writerow(["tree", "dataset", "n", "total_ms_tb"])
        for (cay, bo, n) in sorted(data):
            w.writerow([cay, bo, n, round(data[(cay, bo, n)], 2)])


# ======================================================================
# 3. VE BIEU DO
# ======================================================================
def so(x):
    """Ghi so thuong, khong dung 10^k; dau cham ngan cach hang nghin (1.000, 10.000)."""
    return f"{x:,.0f}".replace(",", ".")


def so2(x):
    """So thoi gian 2 chu so thap phan, kieu Viet Nam: 1.176,32"""
    return f"{x:,.2f}".replace(",", "#").replace(".", ",").replace("#", ".")


# Vi tri chu ghi (don vi diem, lech so voi mau do) cho tung cay de cac nhan khong de len nhau
LECH = {"BST": (8, -16, "left"), "AVL": (-8, 8, "right"), "Treap": (8, -16, "left")}


def ve(data, bo):
    """Ve 1 anh cho 1 bo du lieu: ngang = thoi gian trung binh, doc = so nut n.
    Moi duong xuat phat tu goc toa do (0, 0)."""
    fig, ax = plt.subplots(figsize=(7.5, 4.8), dpi=150)
    moc_n, tmax = set(), 1.0
    for cay in CAY:
        ns = sorted(n for (c, b, n) in data if c == cay and b == bo)
        if not ns:
            continue
        ts = [data[(cay, bo, n)] for n in ns]
        moc_n.update(ns)
        tmax = max(tmax, max(ts))
        # them diem goc (0, 0) de duong ve bat dau tu goc; diem goc khong danh dau
        ax.plot([0] + ts, [0] + ns, marker=DAU[cay], color=MAU[cay], markeredgecolor="#333333",
                lw=2, ms=8, label=cay, markevery=slice(1, None))
        # ghi gia tri thoi gian (ms) tren tung moc cua duong
        dx, dy, can = LECH[cay]
        for n, tg in zip(ns, ts):
            ax.annotate(so2(tg), (tg, n), textcoords="offset points", xytext=(dx, dy), ha=can,
                        fontsize=7.5, color="#222222",
                        bbox=dict(boxstyle="round,pad=0.15", fc="white", ec=MAU[cay], lw=1, alpha=0.9))
    # thang symlog: chua duoc gia tri 0, chenh lech lon giua cac cay van doc duoc
    ax.set_xscale("symlog", linthresh=1)
    moc_t = [0] + [10 ** k for k in range(0, int(math.ceil(math.log10(tmax))) + 1)]
    ax.set_xticks(moc_t)
    ax.set_xticklabels([so(x) for x in moc_t])
    ax.set_xlim(0, moc_t[-1] * 3)
    moc_y = [0] + sorted(moc_n)
    ax.set_yticks(moc_y)
    ax.set_yticklabels([so(n) for n in moc_y])
    ax.set_ylim(0, max(moc_n) * 1.1)
    ax.set_xlabel("Thời gian trung bình chèn + tìm (ms)")
    ax.set_ylabel("Số nút n")
    ax.set_title(f"Thời gian trung bình theo số nút – dữ liệu {TEN_BO[bo]}")
    ax.grid(True, alpha=0.3)
    ax.legend(title="Cây", loc="upper left")          # chu thich mau: BST do, AVL vang, Treap xanh
    fig.tight_layout()
    fig.savefig(os.path.join(HINH, f"thoi_gian_{bo}.png"))
    plt.close(fig)


# ======================================================================
# 4. CHAY
# ======================================================================
def main():
    os.makedirs(HINH, exist_ok=True)
    data = doc_du_lieu()
    ghi_tong_ket(data)
    for bo in ("increasing", "random"):
        ve(data, bo)
    print("Da ve xong 2 anh trong: Dữ liệu thực nghiệm/hinh/ (cung tongket.csv)")


main()

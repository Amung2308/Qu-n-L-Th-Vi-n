#include "Menu.h"
#include <iostream>
using namespace std;
int hienThiMenuChinh() {
    cout << "\n========================================\n";
    cout << "      HE THONG QUAN LY THU VIEN\n";
    cout << "========================================\n";
    cout << "1. Quan ly Sach\n2. Quan ly Doc gia\n3. Muon - Tra sach\n";
    cout << "4. Thong ke - Bao cao\n5. Goi y - Tim kiem nang cao\n0. Thoat\n";
    cout << "========================================\nChon chuc nang: ";
    int luaChon; cin >> luaChon; return luaChon;
}
int hienThiMenuQuanLySach() {
    cout << "\n-- QUAN LY SACH --\n";
    cout << "1. Them sach\n2. Xoa sach\n3. Sua sach\n4. Tim theo ISBN\n";
    cout << "5. In danh muc theo ISBN (AVL)\n6. In danh muc theo ten (BST)\n";
    cout << "7. Tim theo tien to ten (Trie)\n0. Quay lai\nChon: ";
    int luaChon; cin >> luaChon; return luaChon;
}
int hienThiMenuQuanLyDocGia() {
    cout << "\n-- QUAN LY DOC GIA --\n";
    cout << "1. Them doc gia\n2. Xoa doc gia\n3. Sua doc gia\n4. Tim theo CMND\n";
    cout << "5. Thong ke theo loai the\n0. Quay lai\nChon: ";
    int luaChon; cin >> luaChon; return luaChon;
}
int hienThiMenuMuonTra() {
    cout << "\n-- MUON - TRA SACH --\n";
    cout << "1. Lap phieu muon\n2. Tra sach\n3. Xem phieu dang muon\n0. Quay lai\nChon: ";
    int luaChon; cin >> luaChon; return luaChon;
}
int hienThiMenuThongKe() {
    cout << "\n-- THONG KE - BAO CAO --\n";
    cout << "1. Luot muon theo thang/the loai/doc gia\n2. Top 10 sach muon nhieu nhat\n";
    cout << "3. Top 10 doc gia muon nhieu nhat\n4. Xuat bao cao ra file\n5. Do hieu nang (so sanh CTDL)\n0. Quay lai\nChon: ";
    int luaChon; cin >> luaChon; return luaChon;
}
int hienThiMenuGoiYTimKiem() {
    cout << "\n-- GOI Y - TIM KIEM NANG CAO --\n";
    cout << "1. Goi y sach cung the loai (BFS/DFS)\n2. Autocomplete ten sach (Trie)\n0. Quay lai\nChon: ";
    int luaChon; cin >> luaChon; return luaChon;
}

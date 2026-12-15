#include "Trie.h"
#include <iostream>
using namespace std;
NutTrie* taoNutTrie() {
    NutTrie* nut = new NutTrie;
    for (int i = 0; i < 256; i++) nut->con[i] = NULL;
    nut->ketThuc = false;
    return nut;
}
void themTrie(NutTrie* goc, string tenSach) {
    NutTrie* cur = goc;
    for (int i = 0; i < (int)tenSach.length(); i++) {
        unsigned char c = tenSach[i];
        if (cur->con[c] == NULL) cur->con[c] = taoNutTrie();
        cur = cur->con[c];
    }
    cur->ketThuc = true;
}
bool timTrie(NutTrie* goc, string tenSach) {
    NutTrie* cur = goc;
    for (int i = 0; i < (int)tenSach.length(); i++) {
        unsigned char c = tenSach[i];
        if (cur->con[c] == NULL) return false;
        cur = cur->con[c];
    }
    return cur->ketThuc;
}
void thuThapTuTrie(NutTrie* nut, string hienTai, int &soLuongTim) {
    if (nut->ketThuc) { cout << "  " << hienTai << "\n"; soLuongTim++; }
    for (int c = 0; c < 256; c++) if (nut->con[c] != NULL) thuThapTuTrie(nut->con[c], hienTai + (char)c, soLuongTim);
}
void goiYTrie(NutTrie* goc, string tienTo) {
    NutTrie* cur = goc;
    for (int i = 0; i < (int)tienTo.length(); i++) {
        unsigned char c = tienTo[i];
        if (cur->con[c] == NULL) { cout << "Khong co ten sach nao bat dau bang \"" << tienTo << "\".\n"; return; }
        cur = cur->con[c];
    }
    cout << "Cac ten sach bat dau bang \"" << tienTo << "\":\n";
    int soLuongTim = 0;
    thuThapTuTrie(cur, tienTo, soLuongTim);
    if (soLuongTim == 0) cout << "  (khong co ten sach nao hoan chinh voi tien to nay)\n";
}
void giaiPhongTrie(NutTrie* goc) {
    if (goc == NULL) return;
    for (int i = 0; i < 256; i++) giaiPhongTrie(goc->con[i]);
    delete goc;
}

#include "Trie.h"
#include <iostream>
NutTrie* taoNutTrie() {
    NutTrie* nut = new NutTrie;
    for (int i = 0; i < 256; i++) 
        nut->con[i] = NULL;
    nut->ketThuc = false;
    return nut;
}
void themTrie(NutTrie* goc, string tenSach) {
    if (goc == NULL)
        return;
	NutTrie* hienTai = goc;
    for(int i=0;i<tenSach.length(); i++) {
        unsigned char kyTu = tenSach[i];
        if (hienTai->con[kyTu] == NULL) {
            hienTai->con[kyTu] = taoNutTrie();
        }
        hienTai = hienTai->con[kyTu];
	}
	hienTai->ketThuc = true;
}
bool timTrie(NutTrie* goc, string tenSach) {
	NutTrie* hienTai = goc;
    for(int i=0;i<tenSach.length(); i++) {
       unsigned char kyTu = tenSach[i];
        if (hienTai->con[kyTu] == NULL) {
            return false;
        }
        hienTai = hienTai->con[kyTu];
	}
	return hienTai->ketThuc;    
}
void thuThapTuTrie(NutTrie* nut, string hienTai, int& soLuongTim) {
    if (nut->ketThuc) {
        cout << "  " << hienTai << "\n";
        soLuongTim++;
    }
    for (int c = 0; c < 256; c++) {
        if (nut->con[c] != NULL) {
            thuThapTuTrie(nut->con[c], hienTai + (char)c, soLuongTim);
        }
    }
}
void goiYTrie(NutTrie* goc, string tienTo) {
    NutTrie* cur = goc;
    for (int i = 0; i < (int)tienTo.length(); i++) {
        unsigned char c = tienTo[i];
        if (cur->con[c] == NULL) {
            cout << "Khong co ten sach nao bat dau bang \"" << tienTo << "\".\n";
            return;
        }
        cur = cur->con[c];
    }
    cout << "Cac ten sach bat dau bang \"" << tienTo << "\":\n";
    int soLuongTim = 0;
    thuThapTuTrie(cur, tienTo, soLuongTim);
    if (soLuongTim == 0) {
        cout << "  (khong co ten sach nao hoan chinh voi tien to nay)\n";
    }
}

void inYtrie(NutTrie* goc, string tienTo) {
  
}
void giaiPhongTrie(NutTrie* goc) {
    if (goc == NULL)
        return;
    for (int i = 0; i < 256; i++) {
        giaiPhongTrie(goc->con[i]);
    }
    delete goc;
}
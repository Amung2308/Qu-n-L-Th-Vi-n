#include <iostream>
#include <ctime>
#include "Sach.h"
#include "DocGia.h"
#include "PhieuMuon.h"
#include "GiaoDich.h"
#include "AVLTree.h"
#include "BSTree.h"
#include "HashTable.h"
#include "LinkedList.h"
#include "DynamicArray.h"
#include "Graph.h"
#include "Trie.h"
#include "FileManager.h"
#include "Menu.h"
using namespace std;

const int SO_LUONG_TOI_DA = 1000;
const int SO_SACH_MUON_TOI_DA = 3;
const double TIEN_PHAT_MOI_NGAY = 5000;

int layNgay(string ngay) { return stoi(ngay.substr(0, 2)); }
int layThang(string ngay) { return stoi(ngay.substr(3, 2)); }
int layNam(string ngay) { return stoi(ngay.substr(6, 4)); }
int tinhSoNgay(string ngay) { return layNam(ngay) * 360 + layThang(ngay) * 30 + layNgay(ngay); }

string chuanHoaTheLoai(string s) {
    int dau = 0, cuoi = (int)s.length() - 1;
    while (dau <= cuoi && s[dau] == ' ') dau++;
    while (cuoi >= dau && s[cuoi] == ' ') cuoi--;
    string ketQua = (dau <= cuoi) ? s.substr(dau, cuoi - dau + 1) : "";
    for (int i = 0; i < (int)ketQua.length(); i++) {
        if (ketQua[i] >= 'A' && ketQua[i] <= 'Z') ketQua[i] = ketQua[i] - 'A' + 'a';
    }
    return ketQua;
}

void doHieuNang() {
    const int N = 400;
    const int SO_LAN_TIM = 5000;
    clock_t batDau, ketThuc;

    NutAVL* goc1 = NULL;
    NutBST* goc2 = NULL;

    batDau = clock();
    for (int i = 0; i < N; i++) {
        Sach s;
        s.isbn = to_string(1000000 + i);
        s.tenSach = s.isbn;
        s.tacGia = ""; s.theLoai = ""; s.namXuatBan = 0; s.soLuong = 0;
        goc1 = themAVL(goc1, s);
    }
    ketThuc = clock();
    double tgChenAVL = (double)(ketThuc - batDau) / CLOCKS_PER_SEC * 1000;

    batDau = clock();
    for (int i = 0; i < N; i++) {
        Sach s;
        s.isbn = to_string(1000000 + i);
        s.tenSach = s.isbn;
        s.tacGia = ""; s.theLoai = ""; s.namXuatBan = 0; s.soLuong = 0;
        goc2 = themBST(goc2, s);
    }
    ketThuc = clock();
    double tgChenBST = (double)(ketThuc - batDau) / CLOCKS_PER_SEC * 1000;

    string isbnCanTim = to_string(1000000 + N - 1);

    batDau = clock();
    for (int lap = 0; lap < SO_LAN_TIM; lap++) {
        timAVL(goc1, isbnCanTim);
    }
    ketThuc = clock();
    double tgTimAVL = (double)(ketThuc - batDau) / CLOCKS_PER_SEC * 1000;

    batDau = clock();
    for (int lap = 0; lap < SO_LAN_TIM; lap++) {
        NutBST* cur = goc2;
        while (cur != NULL) {
            if (cur->thongTin.tenSach == isbnCanTim) break;
            if (isbnCanTim < cur->thongTin.tenSach) cur = cur->trai;
            else cur = cur->phai;
        }
    }
    ketThuc = clock();
    double tgTimBST = (double)(ketThuc - batDau) / CLOCKS_PER_SEC * 1000;

    cout << "\n=== AVL (tu can bang) vs BST (khong can bang), chen " << N << " phan tu theo ISBN tang dan ===\n";
    cout << "Thoi gian chen     - AVL: " << tgChenAVL << " ms | BST: " << tgChenBST << " ms\n";
    cout << "Thoi gian tim (x" << SO_LAN_TIM << " lan) - AVL: " << tgTimAVL << " ms | BST: " << tgTimBST << " ms\n";
    cout << "(Chen theo thu tu tang dan lam BST bi lech thanh 1 duong thang, nen tim cham han han; AVL luon tu can bang nen on dinh.)\n";

    giaiPhongAVL(goc1);
    giaiPhongBST(goc2);

    NutBam* bangTam[SO_BUCKET];
    khoiTaoBam(bangTam);
    DocGia* dsTam = new DocGia[N];
    for (int i = 0; i < N; i++) {
        DocGia d;
        d.cmnd = to_string(100000000000LL + i);
        d.hoTen = ""; d.email = ""; d.sdt = ""; d.loaiThe = SINH_VIEN;
        dsTam[i] = d;
    }

    batDau = clock();
    for (int i = 0; i < N; i++) themBam(bangTam, dsTam[i]);
    ketThuc = clock();
    double tgChenHash = (double)(ketThuc - batDau) / CLOCKS_PER_SEC * 1000;

    string cmndCanTim = dsTam[N - 1].cmnd;
    DocGia ketQuaTam;

    batDau = clock();
    for (int lap = 0; lap < SO_LAN_TIM; lap++) {
        timBam(bangTam, cmndCanTim, ketQuaTam);
    }
    ketThuc = clock();
    double tgTimHash = (double)(ketThuc - batDau) / CLOCKS_PER_SEC * 1000;

    batDau = clock();
    for (int lap = 0; lap < SO_LAN_TIM; lap++) {
        for (int i = 0; i < N; i++) {
            if (dsTam[i].cmnd == cmndCanTim) break;
        }
    }
    ketThuc = clock();
    double tgTimTuanTu = (double)(ketThuc - batDau) / CLOCKS_PER_SEC * 1000;

    cout << "\n=== Hash Table vs tim tuan tu, " << N << " doc gia ===\n";
    cout << "Thoi gian chen vao Hash Table: " << tgChenHash << " ms\n";
    cout << "Thoi gian tim (x" << SO_LAN_TIM << " lan) - Hash Table: " << tgTimHash << " ms | Tim tuan tu: " << tgTimTuanTu << " ms\n";

    giaiPhongBam(bangTam);
    delete[] dsTam;
}

int main() {
    NutAVL* gocAVL = NULL;
    NutBST* gocBST = NULL;
    NutBam* bangDocGia[SO_BUCKET];
    khoiTaoBam(bangDocGia);
    NutPhieu* dauPhieu = NULL;
    NutPhieu* cuoiPhieu = NULL;
    MangDong lichSuGiaoDich;
    khoiTaoMang(lichSuGiaoDich);
    DoThi doThiTheLoai;
    khoiTaoDoThi(doThiTheLoai);
    NutTrie* gocTrie = taoNutTrie();
    int soPhieuDaTao = 1;

    Sach* dsSachNap = new Sach[SO_LUONG_TOI_DA];
    int soLuongSachNap = 0;
    if (docDanhSachSach("data/sach.dat", dsSachNap, soLuongSachNap, SO_LUONG_TOI_DA)) {
        for (int i = 0; i < soLuongSachNap; i++) {
            gocAVL = themAVL(gocAVL, dsSachNap[i]);
            gocBST = themBST(gocBST, dsSachNap[i]);
            themDinh(doThiTheLoai, dsSachNap[i].isbn);
            themTrie(gocTrie, dsSachNap[i].tenSach);
        }
        for (int i = 0; i < soLuongSachNap; i++) {
            for (int j = i + 1; j < soLuongSachNap; j++) {
                if (chuanHoaTheLoai(dsSachNap[i].theLoai) == chuanHoaTheLoai(dsSachNap[j].theLoai)) {
                    themCanh(doThiTheLoai, dsSachNap[i].isbn, dsSachNap[j].isbn);
                }
            }
        }
        cout << "Da nap " << soLuongSachNap << " sach tu file.\n";
    }
    delete[] dsSachNap;

    DocGia* dsDocGiaNap = new DocGia[SO_LUONG_TOI_DA];
    int soLuongDocGiaNap = 0;
    if (docDanhSachDocGia("data/docgia.dat", dsDocGiaNap, soLuongDocGiaNap, SO_LUONG_TOI_DA)) {
        for (int i = 0; i < soLuongDocGiaNap; i++) themBam(bangDocGia, dsDocGiaNap[i]);
        cout << "Da nap " << soLuongDocGiaNap << " doc gia tu file.\n";
    }
    delete[] dsDocGiaNap;

    bool dangChay = true;
    while (dangChay) {
        int chucNangChinh = hienThiMenuChinh();
        switch (chucNangChinh) {
            case 1: {
                bool oLaiMenuSach = true;
                while (oLaiMenuSach) {
                    int luaChon = hienThiMenuQuanLySach();
                    if (luaChon == 0) { oLaiMenuSach = false; break; }
                    if (luaChon == 1) {
                        Sach s;
                        cout << "Nhap ISBN: ";
                        cin >> s.isbn;
                        cin.ignore();
                        cout << "Nhap ten sach: ";
                        getline(cin, s.tenSach);
                        cout << "Nhap tac gia: ";
                        getline(cin, s.tacGia);
                        cout << "Nhap the loai: ";
                        getline(cin, s.theLoai);
                        cout << "Nhap nam xuat ban: ";
                        cin >> s.namXuatBan;
                        cout << "Nhap so luong: ";
                        cin >> s.soLuong;
                        cin.ignore();

                        gocBST = themBST(gocBST, s);
                        gocAVL = themAVL(gocAVL, s);

                        themDinh(doThiTheLoai, s.isbn);
                        Sach* dsTamThoi = new Sach[SO_LUONG_TOI_DA];
                        int soLuongTam = 0;
                        layTatCaSachAVL(gocAVL, dsTamThoi, soLuongTam);
                        for (int i = 0; i < soLuongTam; i++) {
                            if (dsTamThoi[i].isbn != s.isbn && chuanHoaTheLoai(dsTamThoi[i].theLoai) == chuanHoaTheLoai(s.theLoai)) {
                                themCanh(doThiTheLoai, s.isbn, dsTamThoi[i].isbn);
                            }
                        }
                        delete[] dsTamThoi;
                        themTrie(gocTrie, s.tenSach);

                        cout << "Da them sach vao BST, AVL, do thi the loai va Trie.\n";
                    } else if (luaChon == 2) {
                        string isbnCanXoa;
                        cout << "Nhap ISBN can xoa: ";
                        cin >> isbnCanXoa;
                        gocAVL = xoaAVL(gocAVL, isbnCanXoa);
                        cout << "Da xoa (neu ISBN ton tai) khoi AVL.\n";
                    } else if (luaChon == 3) {
                        string isbn;
                        cout << "Nhap ISBN sach can sua: ";
                        cin >> isbn;
                        NutAVL* ketqua = timAVL(gocAVL, isbn);
                        if (ketqua == NULL) {
                            cout << "Khong tim thay sach nay.\n";
                        } else {
                            cin.ignore();
                            cout << "Ten sach hien tai: " << ketqua->thongTin.tenSach << ". Nhap ten moi: ";
                            getline(cin, ketqua->thongTin.tenSach);
                            cout << "Tac gia hien tai: " << ketqua->thongTin.tacGia << ". Nhap tac gia moi: ";
                            getline(cin, ketqua->thongTin.tacGia);
                            cout << "The loai hien tai: " << ketqua->thongTin.theLoai << ". Nhap the loai moi: ";
                            getline(cin, ketqua->thongTin.theLoai);
                            cout << "Nam xuat ban hien tai: " << ketqua->thongTin.namXuatBan << ". Nhap nam moi: ";
                            cin >> ketqua->thongTin.namXuatBan;
                            cout << "So luong hien tai: " << ketqua->thongTin.soLuong << ". Nhap so luong moi: ";
                            cin >> ketqua->thongTin.soLuong;
                            cin.ignore();
                            cout << "Da cap nhat sach (trong AVL).\n";
                        }
                    } else if (luaChon == 4) {
                        string isbn;
                        cout << "Nhap ISBN can tim: ";
                        cin >> isbn;
                        NutAVL* ketqua = timAVL(gocAVL, isbn);
                        if (ketqua == NULL) {
                            cout << "\nKhong tim thay sach trong AVL.";
                        } else {
                            cout << "Da tim thay sach trong AVL: " << ketqua->thongTin.tenSach << endl;
                        }
                    } else if (luaChon == 5) {
                        inThuTuAVL(gocAVL);
                    } else if (luaChon == 6) {
                        inThuTuBST(gocBST);
                    } else if (luaChon == 7) {
                        string tienTo;
                        cin.ignore();
                        cout << "Nhap tien to ten sach can tim: ";
                        getline(cin, tienTo);
                        goiYTrie(gocTrie, tienTo);
                    } else {
                        cout << "[Dang phat trien]\n";
                    }
                }
                break;
            }
            case 2: {
                bool oLaiMenuDocGia = true;
                while (oLaiMenuDocGia) {
                    int luaChon = hienThiMenuQuanLyDocGia();
                    if (luaChon == 0) { oLaiMenuDocGia = false; break; }
                    if (luaChon == 1) {
                        DocGia dg;
                        cout << "Nhap CMND: ";
                        cin >> dg.cmnd;
                        cin.ignore();
                        cout << "Nhap ho ten: ";
                        getline(cin, dg.hoTen);
                        cout << "Nhap email: ";
                        getline(cin, dg.email);
                        cout << "Nhap SDT: ";
                        getline(cin, dg.sdt);
                        cout << "Nhap loai the (0=Sinh vien, 1=Giang vien, 2=VIP): ";
                        int loai;
                        cin >> loai;
                        cin.ignore();
                        dg.loaiThe = (LoaiThe)loai;
                        themBam(bangDocGia, dg);
                        cout << "Da them doc gia.\n";
                    } else if (luaChon == 2) {
                        string cmndCanXoa;
                        cout << "Nhap CMND can xoa: ";
                        cin >> cmndCanXoa;
                        if (xoaBam(bangDocGia, cmndCanXoa)) cout << "Da xoa.\n";
                        else cout << "Khong tim thay CMND nay.\n";
                    } else if (luaChon == 3) {
                        string cmnd;
                        cout << "Nhap CMND doc gia can sua: ";
                        cin >> cmnd;
                        DocGia dgCu;
                        if (!timBam(bangDocGia, cmnd, dgCu)) {
                            cout << "Khong tim thay doc gia nay.\n";
                        } else {
                            DocGia dgMoi;
                            dgMoi.cmnd = cmnd;
                            cin.ignore();
                            cout << "Ho ten hien tai: " << dgCu.hoTen << ". Nhap ho ten moi: ";
                            getline(cin, dgMoi.hoTen);
                            cout << "Email hien tai: " << dgCu.email << ". Nhap email moi: ";
                            getline(cin, dgMoi.email);
                            cout << "SDT hien tai: " << dgCu.sdt << ". Nhap SDT moi: ";
                            getline(cin, dgMoi.sdt);
                            cout << "Loai the hien tai: " << (int)dgCu.loaiThe << ". Nhap loai the moi (0=Sinh vien, 1=Giang vien, 2=VIP): ";
                            int loai;
                            cin >> loai;
                            cin.ignore();
                            dgMoi.loaiThe = (LoaiThe)loai;
                            themBam(bangDocGia, dgMoi);
                            cout << "Da cap nhat doc gia.\n";
                        }
                    } else if (luaChon == 4) {
                        string cmndCanTim;
                        cout << "Nhap CMND can tim: ";
                        cin >> cmndCanTim;
                        DocGia ketQua;
                        if (timBam(bangDocGia, cmndCanTim, ketQua)) {
                            cout << "Tim thay: " << ketQua.cmnd << " - " << ketQua.hoTen << " - " << ketQua.email << "\n";
                        } else {
                            cout << "Khong tim thay doc gia co CMND nay.\n";
                        }
                    } else {
                        cout << "[Dang phat trien]\n";
                    }
                }
                break;
            }
            case 3: {
                bool oLaiMenuMuonTra = true;
                while (oLaiMenuMuonTra) {
                    int luaChon = hienThiMenuMuonTra();
                    if (luaChon == 0) { oLaiMenuMuonTra = false; break; }
                    if (luaChon == 1) {
                        string cmnd, isbn, ngayMuon, ngayHenTra;
                        cout << "Nhap CMND doc gia: ";
                        cin >> cmnd;
                        DocGia dg;
                        if (!timBam(bangDocGia, cmnd, dg)) {
                            cout << "Khong tim thay doc gia nay.\n";
                        } else {
                            cout << "Nhap ISBN sach: ";
                            cin >> isbn;
                            NutAVL* ketquaSach = timAVL(gocAVL, isbn);
                            if (ketquaSach == NULL) {
                                cout << "Khong tim thay sach nay.\n";
                            } else if (ketquaSach->thongTin.soLuong <= 0) {
                                cout << "Sach da het, khong the cho muon.\n";
                            } else if (demPhieuDangMuon(dauPhieu, cmnd) >= SO_SACH_MUON_TOI_DA) {
                                cout << "Doc gia da muon toi da " << SO_SACH_MUON_TOI_DA << " cuon, khong the muon them.\n";
                            } else {
                                cin.ignore();
                                cout << "Nhap ngay muon (dd/mm/yyyy): ";
                                getline(cin, ngayMuon);
                                cout << "Nhap ngay hen tra (dd/mm/yyyy): ";
                                getline(cin, ngayHenTra);

                                PhieuMuon p;
                                p.maPhieu = "PM" + to_string(soPhieuDaTao);
                                soPhieuDaTao++;
                                p.cmndDocGia = cmnd;
                                p.isbnSach = isbn;
                                p.ngayMuon = ngayMuon;
                                p.ngayHenTra = ngayHenTra;
                                p.ngayTra = "";
                                p.trangThai = DANG_MUON;
                                p.tienPhat = 0;
                                themCuoiPhieu(dauPhieu, cuoiPhieu, p);

                                ketquaSach->thongTin.soLuong--;

                                GiaoDich gd;
                                gd.maPhieu = p.maPhieu;
                                gd.loaiGiaoDich = "MUON";
                                gd.ngayThucHien = ngayMuon;
                                themVaoCuoiMang(lichSuGiaoDich, gd);

                                cout << "Da lap phieu muon: " << p.maPhieu << "\n";
                            }
                        }
                    } else if (luaChon == 2) {
                        string maPhieu, ngayTra;
                        cout << "Nhap ma phieu can tra: ";
                        cin >> maPhieu;
                        PhieuMuon* p = timTheoMaPhieu(dauPhieu, maPhieu);
                        if (p == NULL) {
                            cout << "Khong tim thay phieu muon nay.\n";
                        } else if (p->trangThai == DA_TRA) {
                            cout << "Phieu nay da tra roi.\n";
                        } else {
                            cin.ignore();
                            cout << "Nhap ngay tra (dd/mm/yyyy): ";
                            getline(cin, ngayTra);
                            p->ngayTra = ngayTra;
                            p->trangThai = DA_TRA;

                            if (tinhSoNgay(ngayTra) > tinhSoNgay(p->ngayHenTra)) {
                                int soNgayTre = tinhSoNgay(ngayTra) - tinhSoNgay(p->ngayHenTra);
                                p->tienPhat = soNgayTre * TIEN_PHAT_MOI_NGAY;
                                cout << "Tra tre " << soNgayTre << " ngay, tien phat: " << p->tienPhat << " dong.\n";
                            } else {
                                cout << "Tra dung han, khong bi phat.\n";
                            }

                            NutAVL* ketquaSach = timAVL(gocAVL, p->isbnSach);
                            if (ketquaSach != NULL) {
                                ketquaSach->thongTin.soLuong++;
                            }

                            GiaoDich gd;
                            gd.maPhieu = p->maPhieu;
                            gd.loaiGiaoDich = "TRA";
                            gd.ngayThucHien = ngayTra;
                            themVaoCuoiMang(lichSuGiaoDich, gd);

                            cout << "Da tra sach.\n";
                        }
                    } else if (luaChon == 3) {
                        inPhieuDangMuon(dauPhieu);
                    } else {
                        cout << "[Dang phat trien]\n";
                    }
                }
                break;
            }
            case 4: {
                bool oLaiMenuThongKe = true;
                while (oLaiMenuThongKe) {
                    int luaChon = hienThiMenuThongKe();
                    if (luaChon == 0) { oLaiMenuThongKe = false; break; }
                    if (luaChon == 2) {
                        thongKeTop10SachMuonNhieuNhat(dauPhieu);
                    } else if (luaChon == 3) {
                        thongKeTop10DocGiaMuonNhieuNhat(dauPhieu);
                    } else if (luaChon == 5) {
                        doHieuNang();
                    } else {
                        cout << "[Dang phat trien]\n";
                    }
                }
                break;
            }
            case 5: {
                bool oLaiMenuGoiY = true;
                while (oLaiMenuGoiY) {
                    int luaChon = hienThiMenuGoiYTimKiem();
                    if (luaChon == 0) { oLaiMenuGoiY = false; break; }
                    if (luaChon == 1) {
                        string isbn;
                        cout << "Nhap ISBN sach muon xem goi y cung the loai: ";
                        cin >> isbn;
                        bfsDoThi(doThiTheLoai, isbn);
                        cout << "\n";
                        dfsDoThi(doThiTheLoai, isbn);
                    } else if (luaChon == 2) {
                        string tienTo;
                        cin.ignore();
                        cout << "Nhap tien to ten sach can tim: ";
                        getline(cin, tienTo);
                        goiYTrie(gocTrie, tienTo);
                    } else {
                        cout << "[Dang phat trien]\n";
                    }
                }
                break;
            }
            case 0:
                dangChay = false;
                cout << "\nCam on da su dung chuong trinh. Tam biet!\n";
                break;
            default:
                cout << "\nLua chon khong hop le, vui long thu lai.\n";
                break;
        }
    }

    Sach* dsSachLuu = new Sach[SO_LUONG_TOI_DA];
    int soLuongSachLuu = 0;
    layTatCaSachAVL(gocAVL, dsSachLuu, soLuongSachLuu);
    ghiDanhSachSach("data/sach.dat", dsSachLuu, soLuongSachLuu);
    delete[] dsSachLuu;

    DocGia* dsDocGiaLuu = new DocGia[SO_LUONG_TOI_DA];
    int soLuongDocGiaLuu = 0;
    layTatCaDocGiaBam(bangDocGia, dsDocGiaLuu, soLuongDocGiaLuu);
    ghiDanhSachDocGia("data/docgia.dat", dsDocGiaLuu, soLuongDocGiaLuu);
    delete[] dsDocGiaLuu;

    cout << "Da luu " << soLuongSachLuu << " sach va " << soLuongDocGiaLuu << " doc gia ra file.\n";

    giaiPhongAVL(gocAVL);
    giaiPhongBST(gocBST);
    giaiPhongBam(bangDocGia);
    giaiPhongDanhSachPhieu(dauPhieu);
    giaiPhongMang(lichSuGiaoDich);
    giaiPhongTrie(gocTrie);

    return 0;
}

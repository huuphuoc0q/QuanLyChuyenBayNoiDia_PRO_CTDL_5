#include "FileStore.h"
#include "Validation.h"

#include <sstream>
#include <windows.h>

namespace {
const KhachHang dsKhachHangMau[] = {
    KhachHang(1, "Nguyễn Minh Quân", "079204001234"),
    KhachHang(2, "Trần Thị Thanh Thảo", "084305005678"),
    KhachHang(3, "Lê Hoàng Phúc", "001203009012"),
    KhachHang(4, "Phạm Ngọc Mai Anh", "048304003456"),
    KhachHang(5, "Võ Quốc Bảo", "092202007890")
};

bool laKhachHangMau(const std::string& name, const std::string& cmnd) {
    for (std::size_t i = 0; i < sizeof(dsKhachHangMau) / sizeof(dsKhachHangMau[0]); ++i) {
        if (dsKhachHangMau[i].getName() == name &&
            dsKhachHangMau[i].getCmnd() == cmnd) {
            return true;
        }
    }
    return false;
}
}

void FileStore::loadMayBay(MayBay* dsMayBay, int& sizeDSMayBay) {
    std::ifstream fi("data/MayBay.txt"); 
    sizeDSMayBay = 0; 
    std::string tmpSoHieu_ = "";
    int tmpSoCho_ = 0; 
    while(fi>>tmpSoHieu_ >> tmpSoCho_){
        dsMayBay[sizeDSMayBay++] = MayBay(tmpSoHieu_, tmpSoCho_); 
    }
    fi.close(); 
}

void FileStore::loadChuyenBay(Tree<ChuyenBay>& dsChuyenBay, int& sizeDSChuyenBay, MayBay* &dsMayBay, int& sizeDSMayBay) {
    std::ifstream fi("data/ChuyenBay.txt");
    sizeDSChuyenBay = 0; 
    
    std::string maCB = "";
    std::string soHieu = "";
    std::string ngay = "";
    std::string sanDen = "";
    int st = 0; 

    while(fi>>maCB>>soHieu>>ngay>>sanDen>>st) {
        if (st < 0 || st > 3) {
            std::cerr << "Bỏ qua chuyến bay " << maCB
                      << " vì trạng thái trong data/ChuyenBay.txt không hợp lệ.\n";
            continue;
        }

        const int trangThai = st;
        MayBay* mbCB = nullptr;
        for(int i = 0; i<sizeDSMayBay; i++){
            if(dsMayBay[i].getSoHieu() == soHieu){
                mbCB = &dsMayBay[i]; 
                break; 
            }
        } 
        ChuyenBay cbHienTai = ChuyenBay(maCB, mbCB, soHieu, ngay, sanDen, trangThai);
        if (mbCB == nullptr) continue;  
        int soCho_ = mbCB->getSoCho();
        cbHienTai.khoiTaoGheTrong(soCho_, 0);
        dsChuyenBay.insert(cbHienTai); 
        sizeDSChuyenBay++;
    }
    fi.close(); 
}

void FileStore::loadKhachHang(std::vector<KhachHang>& dsKhachHang, int& sizeKhachHang) {
    dsKhachHang.clear();
    sizeKhachHang = 0;

    std::ifstream fi("data/KhachHang.txt");
    if (!fi.is_open()) {
        std::cerr << "Không thể mở data/KhachHang.txt để đọc danh sách khách hàng.\n";
        return;
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(fi, line)) {
        ++lineNumber;
        std::istringstream lineStream(line);
        int stt;
        if (!(lineStream >> stt)) {
            if (line.find_first_not_of(" \t\r") != std::string::npos) {
                std::cerr << "Bỏ qua dòng " << lineNumber
                          << " không có số thứ tự hợp lệ trong data/KhachHang.txt.\n";
            }
            continue;
        }

        std::vector<std::string> fields;
        std::string field;
        while (lineStream >> field) {
            fields.push_back(field);
        }

        std::size_t cmndIndex = fields.size();
        for (std::size_t i = 0; i < fields.size(); ++i) {
            if (Validation::validCMND(fields[i])) {
                cmndIndex = i;
                break;
            }
        }

        if (cmndIndex == fields.size() || cmndIndex == 0) {
            std::cerr << "Bỏ qua dòng " << lineNumber
                      << " thiếu tên hoặc CCCD hợp lệ trong data/KhachHang.txt.\n";
            continue;
        }

        std::string name;
        for (std::size_t i = 0; i < cmndIndex; ++i) {
            if (!name.empty()) name += ' ';
            name += fields[i];
        }

        if (laKhachHangMau(name, fields[cmndIndex])) continue;
        dsKhachHang.push_back(KhachHang(stt, name, fields[cmndIndex]));
    }

    if (fi.bad()) {
        std::cerr << "Lỗi khi đọc data/KhachHang.txt.\n";
    }
    sizeKhachHang = static_cast<int>(dsKhachHang.size());
}

void FileStore::loadVe(Tree<ChuyenBay>& dsChuyenBay,
                       const std::vector<KhachHang>& dsKhachHang,
                       std::vector<Ve>& dsVe) {
    dsVe.clear();
    std::ifstream fi("data/KhachHang.txt");
    if (!fi.is_open()) {
        std::cerr << "Không thể mở data/KhachHang.txt để đọc danh sách vé.\n";
    }

    std::string line;
    int lineNumber = 0;
    while (fi.is_open() && std::getline(fi, line)) {
        ++lineNumber;
        std::istringstream lineStream(line);
        int stt;
        if (!(lineStream >> stt)) continue;

        std::vector<std::string> fields;
        std::string field;
        while (lineStream >> field) fields.push_back(field);

        std::size_t cmndIndex = fields.size();
        for (std::size_t i = 0; i < fields.size(); ++i) {
            if (Validation::validCMND(fields[i])) {
                cmndIndex = i;
                break;
            }
        }

        if (cmndIndex == fields.size() || cmndIndex == 0 ||
            fields.size() < cmndIndex + 4) {
            continue;
        }

        const std::string maVe = fields[cmndIndex + 1];
        const std::string maCB = fields[cmndIndex + 2];
        int soGhe;
        std::istringstream seatStream(fields[cmndIndex + 3]);
        char trailingCharacter;
        if (!(seatStream >> soGhe) || (seatStream >> trailingCharacter) || soGhe <= 0) {
            std::cerr << "Bỏ qua vé ở dòng " << lineNumber
                      << " vì số ghế trong data/KhachHang.txt không hợp lệ.\n";
            continue;
        }

        Node<ChuyenBay>* flightNode =
            dsChuyenBay.search(ChuyenBay(maCB, nullptr, "", "", "", 0));
        if (flightNode == nullptr || flightNode->data_.getStatus() == 0 ||
            flightNode->data_.getMB() == nullptr ||
            soGhe > flightNode->data_.getMB()->getSoCho()) {
            std::cerr << "Bỏ qua vé " << maVe
                      << " vì chuyến bay hoặc số ghế không hợp lệ.\n";
            continue;
        }

        std::string name;
        for (std::size_t i = 0; i < cmndIndex; ++i) {
            if (!name.empty()) name += ' ';
            name += fields[i];
        }
        if (laKhachHangMau(name, fields[cmndIndex])) continue;
        const KhachHang khachHang(stt, name, fields[cmndIndex]);
        Ve ve(maVe, maCB, &flightNode->data_, soGhe - 1, khachHang);

        bool duplicate = false;
        for (std::size_t i = 0; i < dsVe.size(); ++i) {
            if (dsVe[i].getMaVe() == maVe ||
                (dsVe[i].getMaCB() == maCB && dsVe[i].getSoGhe() == soGhe - 1)) {
                duplicate = true;
                break;
            }
        }
        if (duplicate || !flightNode->data_.kiemtraGheTrong(soGhe - 1)) {
            std::cerr << "Bỏ qua vé " << maVe << " vì vé hoặc ghế bị trùng.\n";
            continue;
        }

        flightNode->data_.themVe(ve);
        dsVe.push_back(ve);
    }

    if (fi.bad()) {
        std::cerr << "Lỗi khi đọc dữ liệu vé trong data/KhachHang.txt.\n";
    }
    fi.close();

    std::vector<ChuyenBay*> flights;
    dsChuyenBay.getList(flights);
    WIN32_FIND_DATAA ticketFileData;
    HANDLE ticketSearch = FindFirstFileA("data/DATA_VE/*.txt", &ticketFileData);
    if (ticketSearch != INVALID_HANDLE_VALUE) {
        do {
            const std::string ticketFileName = ticketFileData.cFileName;
            const std::size_t extensionIndex = ticketFileName.find_last_of('.');
            std::ifstream ticketFile("data/DATA_VE/" + ticketFileName);
            std::string storedMaVe;
            int soGhe;
            char openingBracket;
            int stt;
            if (!(ticketFile >> storedMaVe >> soGhe >> openingBracket >> stt) ||
                openingBracket != '[' || soGhe <= 0 || extensionIndex == std::string::npos ||
                storedMaVe != ticketFileName.substr(0, extensionIndex)) {
                continue;
            }

            std::vector<std::string> customerFields;
            std::string customerField;
            while (ticketFile >> customerField) customerFields.push_back(customerField);
            if (customerFields.empty() || customerFields.back().empty() ||
                customerFields.back()[customerFields.back().size() - 1] != ']') {
                continue;
            }

            std::string cmnd = customerFields.back();
            cmnd.erase(cmnd.size() - 1);
            if (!Validation::validCMND(cmnd) || customerFields.size() < 2) continue;

            std::string name;
            for (std::size_t i = 0; i + 1 < customerFields.size(); ++i) {
                if (!name.empty()) name += ' ';
                name += customerFields[i];
            }
            if (laKhachHangMau(name, cmnd)) continue;

            ChuyenBay* matchedFlight = nullptr;
            for (std::size_t i = 0; i < flights.size(); ++i) {
                const std::string expectedMaVe = flights[i]->getMaCB() +
                    (soGhe < 10 ? "0" : "") + std::to_string(soGhe);
                if (expectedMaVe == storedMaVe) {
                    matchedFlight = flights[i];
                    break;
                }
            }

            if (matchedFlight == nullptr || matchedFlight->getStatus() == 0 ||
                matchedFlight->getMB() == nullptr ||
                soGhe > matchedFlight->getMB()->getSoCho()) {
                std::cerr << "Bỏ qua vé " << storedMaVe
                          << " vì không tìm được chuyến bay hoặc số ghế hợp lệ.\n";
                continue;
            }

            bool duplicate = false;
            for (std::size_t i = 0; i < dsVe.size(); ++i) {
                if (dsVe[i].getMaVe() == storedMaVe ||
                    (dsVe[i].getMaCB() == matchedFlight->getMaCB() &&
                     dsVe[i].getSoGhe() == soGhe - 1)) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate || !matchedFlight->kiemtraGheTrong(soGhe - 1)) continue;

            const KhachHang khachHang(stt, name, cmnd);
            Ve ve(storedMaVe, matchedFlight->getMaCB(), matchedFlight, soGhe - 1, khachHang);
            matchedFlight->themVe(ve);
            dsVe.push_back(ve);
        } while (FindNextFileA(ticketSearch, &ticketFileData));
        FindClose(ticketSearch);
    }

    int nextSampleCustomerId = 0;
    for (std::size_t i = 0; i < dsKhachHang.size(); ++i) {
        if (dsKhachHang[i].getStt() > nextSampleCustomerId) {
            nextSampleCustomerId = dsKhachHang[i].getStt();
        }
    }
    for (std::size_t i = 0; i < dsVe.size(); ++i) {
        const int customerId = dsVe[i].getKhachHang().getStt();
        if (customerId > nextSampleCustomerId) nextSampleCustomerId = customerId;
    }

    const std::size_t sampleCustomerCount =
        sizeof(dsKhachHangMau) / sizeof(dsKhachHangMau[0]);
    for (std::size_t i = 0; i < flights.size(); ++i) {
        if (flights[i]->getStatus() == 0 || flights[i]->getMB() == nullptr) continue;

        const int sampleCount = flights[i]->getMB()->getSoCho() <
                static_cast<int>(sampleCustomerCount)
            ? flights[i]->getMB()->getSoCho()
            : static_cast<int>(sampleCustomerCount);
        for (int seat = 0; seat < sampleCount; ++seat) {
            if (!flights[i]->kiemtraGheTrong(seat)) continue;

            const std::string maVe = flights[i]->getMaCB() +
                (seat + 1 < 10 ? "0" : "") + std::to_string(seat + 1);
            bool duplicateTicketCode = false;
            for (std::size_t j = 0; j < dsVe.size(); ++j) {
                if (dsVe[j].getMaVe() == maVe) {
                    duplicateTicketCode = true;
                    break;
                }
            }
            if (duplicateTicketCode) continue;

            const KhachHang& customer = dsKhachHangMau[seat];
            const KhachHang sampleCustomer(nextSampleCustomerId + seat + 1,
                                           customer.getName(), customer.getCmnd());
            Ve sampleTicket(maVe, flights[i]->getMaCB(), flights[i], seat, sampleCustomer, true);
            flights[i]->themVe(sampleTicket);
            dsVe.push_back(sampleTicket);
        }
        nextSampleCustomerId += sampleCount;
    }

    for (std::size_t i = 0; i < flights.size(); ++i) {
        if (flights[i]->getStatus() == 2 || flights[i]->getStatus() == 3) {
            const std::vector<int> seats = flights[i]->getDSGheTrong();
            for (std::size_t j = 0; j < seats.size(); ++j) {
                if (flights[i]->kiemtraGheTrong(static_cast<int>(j))) {
                    flights[i]->xoaGheTrong(static_cast<int>(j));
                }
            }
        }
    }
}

void FileStore::luuThongTinKH(const std::vector<Ve>& dsVe_) {
    std::ofstream fo("data/KhachHang.txt", std::ios::out | std::ios::trunc); 
    for(int i = 0; i<dsVe_.size(); i++) {
        if (dsVe_[i].isSample()) continue;
        fo << dsVe_[i].getKhachHang().getStt()<< " "
        << dsVe_[i].getKhachHang().getName() <<" "
        << dsVe_[i].getKhachHang().getCmnd() <<" "
        << dsVe_[i].getMaVe() <<" "
        << dsVe_[i].getMaCB() <<" "
        << dsVe_[i].getSoGhe() + 1 <<" " <<std::endl;
    }
    fo.close(); 
}

void FileStore::luuVe(std::vector<Ve>& DSVe_) {
    for(int i=0;i<DSVe_.size(); i++){
        if (DSVe_[i].isSample()) continue;
        std::string nameVe_ = DSVe_[i].getMaVe();
        std::ofstream fo("data/DATA_VE/" + nameVe_ + ".txt",std::ios::out);  
            fo<<DSVe_[i].getMaVe()<<" "<<DSVe_[i].getSoGhe() + 1<<" "<<
                "["<<DSVe_[i].getKhachHang().getStt()<<" "<<
                DSVe_[i].getKhachHang().getName()<<" "<<
                DSVe_[i].getKhachHang().getCmnd()<<"]"<<std::endl;
        fo.close(); 
    }
}

void FileStore::xoaVe(std::string maVe_) {
    std::string duong_dan = "data/DATA_VE/" + maVe_ + ".txt";
    int tmp = std::remove(duong_dan.c_str());
}

void FileStore::cleanVe(std::vector<Ve>& dsVe){
    int sizeDSVe_ = dsVe.size();
    for(int i = 0; i<sizeDSVe_; i++) {
        xoaVe(dsVe[i].getMaVe());
    }
    std::ofstream("data/KhachHang.txt", std::ios::trunc);
}


void FileStore::loadTaiKhoanAdmin(std::string& user, std::string& pass){
    std::ifstream fi("data/Admin.txt"); 
    fi>>user>>pass; 
    fi.close(); 
}
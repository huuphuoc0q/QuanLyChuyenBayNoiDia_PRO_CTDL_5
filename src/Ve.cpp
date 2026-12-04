#include "../include/Ve.h"

//Constructor - Minh Tien 
Ve::Ve(){
    maVe_ = "";
    maChuyenBay_ = "";
    cb_ = nullptr;
    soGhe_ = -1; 
    khachHang_ = KhachHang(); 
    isSample_ = false;
}
Ve::Ve(std::string maVe, std::string maChuyenBay, ChuyenBay* cb, int soGhe,
       KhachHang khachHang, bool isSample){
    maVe_ = maVe;
    maChuyenBay_ = maChuyenBay;
    cb_ = cb; 
    soGhe_ = soGhe; 
    khachHang_ = khachHang; 
    isSample_ = isSample;
} 

//Getter/ Setter - Mong Tien
std::string Ve::getMaVe() const {
    return maVe_; 
}
KhachHang Ve::getKhachHang() const {
    return khachHang_; 
}
int Ve::getSoGhe() const {
    return soGhe_; 
} 
std::string Ve::getMaCB() const {
    return maChuyenBay_; 
}
ChuyenBay* Ve::getCB() const {
    return cb_; 
}
bool Ve::isSample() const {
    return isSample_;
}

//Xuat xu ly
void Ve::xuat() const {
    std::cout << "Mã vé: " << maVe_
              << " - Mã chuyến bay: " << maChuyenBay_
              << " - Số ghế: " << soGhe_ + 1
              << " - Khách hàng: " << khachHang_.getName()
              << " - CCCD: " << khachHang_.getCmnd() << std::endl;
}

std::ostream& operator<<(std::ostream& out, const Ve& p){
    const std::string name = p.khachHang_.getName();
    std::size_t nameLength = 0;
    for (unsigned char character : name) {
        if ((character & 0xC0) != 0x80) ++nameLength;
    }
    const std::size_t nameWidth = 24;
    const std::size_t namePadding =
        nameLength < nameWidth ? nameWidth - nameLength : 0;
    out
    << "  " << std::setw(9) << p.maVe_
    << "  " << std::setw(15) << p.maChuyenBay_
    << "  " << std::setw(7) << p.soGhe_ + 1
    << "  " << std::string(namePadding, ' ') << name
    << "  " << std::setw(13) << p.khachHang_.getCmnd() <<"\n";
    return out; 
}

bool Ve::operator==(const Ve& other) const {
    return maVe_ == other.maVe_; 
}

bool Ve::operator!=(const Ve& other) const {
    return !(*this==other); 
}

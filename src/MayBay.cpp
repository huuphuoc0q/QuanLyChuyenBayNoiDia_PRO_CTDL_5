#include "MayBay.h"
#include<iostream>
#include<string> 


//Constructor - Minh Tien
MayBay::MayBay() {
    soHieu_ = "";
    soCho_ = 0;
}

MayBay::MayBay(const std::string& soHieu_, const int& soCho_) {
    this->soHieu_ = soHieu_;
    this->soCho_ = soCho_;
}

//Getter, Setter - Mong Tien
std::string MayBay::getSoHieu() const{
    return  soHieu_; 
}

int MayBay::getSoCho() const{ 
    return soCho_; 
}

//Ham xu ly
void MayBay::xuat() const { 
    std::cout << "Mã số hiệu: " << soHieu_
              << " - Số lượng chỗ ngồi là " << soCho_ << std::endl;
}

// MayBay::~MayBay(){}; 
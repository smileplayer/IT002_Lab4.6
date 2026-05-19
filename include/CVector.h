#ifndef CVECTOR_H
#define CVECTOR_H

#include <iostream>
#include <vector>

class CVector
{
private:
    std::vector<double> toaDo; // Các thành phần toạ độ

public:
    // === THIẾT LẬP ============================================================

    explicit CVector(int soChieu = 0); // Tạo vector n chiều, mọi toạ độ = 0

    // === GETTER ===============================================================

    int getSoChieu() const; // Trả về số chiều của vector

    // === NHẬP / XUẤT ==========================================================

    friend std::istream& operator>>(std::istream& in, CVector& v); // Nhập số chiều và toạ độ từ bàn phím
    friend std::ostream& operator<<(std::ostream& out, const CVector& v); // In vector dạng (x1, x2, ..., xn)

    // === TOÁN TỬ SỐ HỌC =======================================================

    CVector operator+(const CVector& b) const; // Cộng hai vector cùng chiều
    CVector operator-(const CVector& b) const; // Trừ hai vector cùng chiều
    CVector operator*(double k) const; // Nhân vector với vô hướng (v * k)
    double  operator*(const CVector& b)  const; // Tích vô hướng hai vector cùng chiều

    // Non-member friend để hỗ trợ k * v (vô hướng nhân vector)
    friend CVector operator*(double k, const CVector& v); // Nhân vô hướng với vector (k * v)

    // === TÍNH TOÁN ============================================================

    double tinhDoDai() const; // Độ dài (chuẩn Euclidean) của vector
    double tinhGoc(const CVector& b) const; // Góc (độ) giữa hai vector cùng chiều
};

#endif // CVECTOR_H

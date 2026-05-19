#include <cmath>
#include <iostream>
#include <string>
#include <stdexcept>
#include "CVector.h"

using namespace std;

/* Hàm: readDouble
 * Giải thuật: 1. Đọc cả dòng bằng getline.
 *             2. Parse thành double bằng stod; kiểm tra không ký tự thừa.
 *             3. Nếu thất bại: thông báo và lặp lại.
 * Input     : prompt — chuỗi nhắc nhập (const char*)
 * Output    : double hợp lệ (0.0 nếu EOF)
 */
static double readDouble(const char* prompt)
{
    double value = 0.0;
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
        {
            if (cin.eof()) throw runtime_error ("Loi doc du lieu (EOF).");
            cin.clear();
            continue;
        }

        bool ok = false;
        try
        {
            size_t pos = 0;
            value = stod(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            ok = (pos == line.size() && !line.empty());
        }
        catch (...) { ok = false; }

        if (ok) break;
        cout << "  [!] Vui long nhap so thuc hop le.\n";
    }
    return value;
}

/* Hàm: format
 * Giải thuật: 1. Làm tròn x đến 4 chữ số thập phân.
 *             2. Nếu |x| < EPS thì coi là 0 (tránh hiển thị -0 hay 1e-10).
 * Input     : x — giá trị double cần chuẩn hoá
 * Output    : double đã làm tròn và loại bỏ nhiễu số nhỏ
 */
static double format(double x)
{
    x = round(x * 10000.0) / 10000.0;
    if (fabs(x) < 1e-9)
        x = 0.0;
    return x;
}

int main()
{
    CVector a, b;

    try
    {
        cout << "Nhap vector A:\n";
        cin >> a;
        cout << "Nhap vector B:\n";
        cin >> b;
    }
    catch (const runtime_error& e)
    {
        cout << "\n  [!] " << e.what() << "\n";
        return 1;
    }

    cout << "\n=== THONG TIN VECTOR ===\n"
         << "  A = " << a << "\n"
         << "  B = " << b << "\n";

    // ── Phép toán ──────────────────────────────────────────────────────────────
    cout << "\n=== TINH TOAN ===\n";

    try { cout << "  A + B = " << (a + b) << "\n"; }
    catch (const invalid_argument& e)
    { cout << "  [!] " << e.what() << "\n"; }

    try { cout << "  A - B = " << (a - b) << "\n"; }
    catch (const invalid_argument& e)
    { cout << "  [!] " << e.what() << "\n"; }

    try { cout << "  A . B (tich vo huong) = " << format(a * b) << "\n"; }
    catch (const invalid_argument& e)
    { cout << "  [!] " << e.what() << "\n"; }

    double x1, x2;
    try
    {
        x1 = readDouble(" Nhap he so nhan voi A: ");
        x2 = readDouble(" Nhap he so nhan voi B: ");
    }
    catch (const runtime_error& e)
    {
        cout << "\n  [!] " << e.what() << "\n";
        return 1;
    }
    cout << "  A * " << x1 << " = " << (a * x1)  << "\n"
         << "  " << x2 << " * B = " << (x2 * b)  << "\n";

    // ── Độ dài ─────────────────────────────────────────────────────────────────
    cout << "\n=== DO DAI ===\n"
         << "  |A| = " << format(a.tinhDoDai()) << "\n"
         << "  |B| = " << format(b.tinhDoDai()) << "\n";

    // ── Góc ────────────────────────────────────────────────────────────────────
    cout << "\n=== GOC GIUA A VA B ===\n";
    try { cout << "  Goc(A, B) = " << format(a.tinhGoc(b)) << " do\n"; }
    catch (const invalid_argument& e)
    { cout << "  [!] " << e.what() << "\n"; }

    return 0;
}


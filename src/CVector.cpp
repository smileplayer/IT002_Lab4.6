#include "CVector.h"

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>
#include <algorithm> // max
#include <cctype>    // isspace

using namespace std;

// ===============================================================================
// HẰNG SỐ NỘI BỘ
// ===============================================================================

static constexpr double EPS = 1e-9;                    // Ngưỡng so sánh số thực
static const double     PI  = acos(-1.0);         // Hằng số π (không dùng M_PI)

// ===============================================================================
// HÀM HỖ TRỢ NỘI BỘ (static — không xuất ra ngoài file)
// ===============================================================================

/* Hàm: readPosInt
 * Giải thuật: 1. Đọc cả dòng bằng getline.
 *             2. Parse thành long long bằng stoll; kiểm tra không ký tự thừa.
 *             3. Kiểm tra giá trị > 0.
 *             4. Nếu thất bại: thông báo và lặp lại.
 * Input     : prompt — chuỗi nhắc nhập (const char*)
 * Output    : int > 0 hợp lệ (1 nếu EOF)
 */
static int readPosInt(const char* prompt)
{
    int value = 1;
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
        {
            if (cin.eof()) throw runtime_error ("Loi nhap du lieu (EOF).");
            cin.clear();
            continue;
        }

        bool ok = false;
        try
        {
            size_t pos = 0;
            long long tmp = stoll(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            if (pos == line.size() && !line.empty() && tmp > 0)
            {
                value = int(tmp);
                ok = true;
            }
        }
        catch (...) { ok = false; }

        if (ok) break;
        cout << "  [!] Vui long nhap so nguyen duong.\n";
    }
    return value;
}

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
    if (fabs(x) < EPS)
        x = 0.0;
    return x;
}

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo: CVector
 * Giải thuật: Khởi tạo vector n chiều, tất cả toạ độ = 0.
 *             Nếu soChieu <= 0 thì tạo vector rỗng (0 chiều).
 * Input     : soChieu — số chiều (mặc định 0)
 * Output    : Không có
 */
CVector::CVector(int soChieu)
    : toaDo(max(soChieu, 0), 0.0)
{}

// ===============================================================================
// GETTER
// ===============================================================================

/* Phương thức: getSoChieu
 * Giải thuật: Trả về kích thước vector toaDo.
 * Input     : Không có
 * Output    : int — số chiều của vector (>= 0)
 */
int CVector::getSoChieu() const
{
    return int(toaDo.size());
}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Hàm bạn: operator>>
 * Giải thuật: 1. Đọc số chiều n (> 0) bằng readPosInt.
 *             2. Resize toaDo về n phần tử.
 *             3. Lần lượt đọc từng toạ độ bằng readDouble.
 * Input     : in — luồng nhập (istream&)
 *             v  — vector cần gán (CVector&)
 * Output    : istream& để hỗ trợ chuỗi nhập
 */
istream& operator>>(istream& in, CVector& v)
{
    int n = readPosInt("  Nhap so chieu: ");
    v.toaDo.assign(n, 0.0);

    for (int i = 0; i < n; ++i)
    {
        string prompt = "  Nhap toa do thu " + to_string(i + 1)
                           + ": ";
        v.toaDo[i] = readDouble(prompt.c_str());
    }
    return in;
}

/* Hàm bạn: operator<<
 * Giải thuật: In dạng "(x1, x2, ..., xn)".
 *             Vector rỗng in "(rong)".
 * Input     : out — luồng xuất (ostream&)
 *             v   — vector cần in (const CVector&)
 * Output    : ostream& để hỗ trợ chuỗi xuất
 */
ostream& operator<<(ostream& out, const CVector& v)
{
    out << '(';
    if (v.toaDo.empty())
    {
        out << "rong)";
        return out;
    }
    for (size_t i = 0; i < v.toaDo.size(); ++i)
    {
        if (i) out << ", ";
        out << format(v.toaDo[i]);
    }
    out << ')';
    return out;
}

// ===============================================================================
// TOÁN TỬ SỐ HỌC
// ===============================================================================

/* Phương thức: operator+
 * Giải thuật: Cộng từng toạ độ tương ứng.
 *             Nếu hai vector khác chiều: ném invalid_argument.
 * Input     : b — vector cộng vào (const CVector&)
 * Output    : CVector mới là tổng
 */
CVector CVector::operator+(const CVector& b) const
{
    if (toaDo.size() != b.toaDo.size())
        throw invalid_argument("Phep cong: hai vector phai cung so chieu.");

    CVector result(int(toaDo.size()));
    for (size_t i = 0; i < toaDo.size(); ++i)
        result.toaDo[i] = toaDo[i] + b.toaDo[i];
    return result;
}

/* Phương thức: operator-
 * Giải thuật: Trừ từng toạ độ tương ứng.
 *             Nếu hai vector khác chiều: ném invalid_argument.
 * Input     : b — vector bị trừ (const CVector&)
 * Output    : CVector mới là hiệu
 */
CVector CVector::operator-(const CVector& b) const
{
    if (toaDo.size() != b.toaDo.size())
        throw invalid_argument("Phep tru: hai vector phai cung so chieu.");

    CVector result(int(toaDo.size()));
    for (size_t i = 0; i < toaDo.size(); ++i)
        result.toaDo[i] = toaDo[i] - b.toaDo[i];
    return result;
}

/* Phương thức: operator* (vector * vô hướng)
 * Giải thuật: Nhân từng toạ độ với k.
 * Input     : k — hệ số vô hướng (double)
 * Output    : CVector mới đã nhân vô hướng
 */
CVector CVector::operator*(double k) const
{
    CVector result(int(toaDo.size()));
    for (size_t i = 0; i < toaDo.size(); ++i)
        result.toaDo[i] = toaDo[i] * k;
    return result;
}

/* Hàm bạn: operator* (vô hướng * vector)
 * Giải thuật: Uỷ quyền cho operator*(double) của v.
 * Input     : k — hệ số vô hướng (double)
 *             v — vector (const CVector&)
 * Output    : CVector mới đã nhân vô hướng
 */
CVector operator*(double k, const CVector& v)
{
    return v * k;
}

/* Phương thức: operator* (tích vô hướng)
 * Giải thuật: Tính tổng toaDo[i] * b.toaDo[i] cho mọi i.
 *             Nếu hai vector khác chiều: ném invalid_argument.
 * Input     : b — vector tích vô hướng (const CVector&)
 * Output    : double — tích vô hướng
 */
double CVector::operator*(const CVector& b) const
{
    if (toaDo.size() != b.toaDo.size())
        throw invalid_argument("Tich vo huong: hai vector phai cung so chieu.");

    double result = 0.0;
    for (size_t i = 0; i < toaDo.size(); ++i)
        result += toaDo[i] * b.toaDo[i];
    return result;
}

// ===============================================================================
// TÍNH TOÁN
// ===============================================================================

/* Phương thức: tinhDoDai
 * Giải thuật: Tính căn bậc hai của tổng bình phương các toạ độ (chuẩn Euclid).
 * Input     : Không có
 * Output    : double — độ dài vector (>= 0)
 */
double CVector::tinhDoDai() const
{
    double sum = 0.0;
    for (size_t i = 0; i < toaDo.size(); ++i)
        sum += toaDo[i] * toaDo[i];
    return sqrt(sum);
}

/* Phương thức: tinhGoc
 * Giải thuật: 1. Kiểm tra hai vector cùng chiều; nếu không: ném exception.
 *             2. Tính tích độ dài: |A| * |B|.
 *             3. Nếu một trong hai vector là vector 0: ném exception (góc không xác định).
 *             4. Tính cos = (A·B) / (|A|*|B|), clamp vào [-1, 1] tránh lỗi dấu phẩy động.
 *             5. Trả về acos(cos) * 180 / PI (đơn vị độ).
 * Input     : b — vector thứ hai (const CVector&)
 * Output    : double — góc giữa hai vector tính bằng độ, thuộc [0°, 180°]
 */
double CVector::tinhGoc(const CVector& b) const
{
    if (toaDo.size() != b.toaDo.size())
        throw invalid_argument("Tinh goc: hai vector phai cung so chieu.");

    double doDaiA = tinhDoDai();
    double doDaiB = b.tinhDoDai();

    if (doDaiA < EPS || doDaiB < EPS)
        throw invalid_argument("Tinh goc: khong xac dinh goc voi vector 0.");

    double cosGoc = (*this * b) / (doDaiA * doDaiB);

    // Clamp vào [-1, 1] để tránh lỗi domain của acos do sai số dấu phẩy động
    if (cosGoc >  1.0) cosGoc =  1.0;
    if (cosGoc < -1.0) cosGoc = -1.0;

    double goc = acos(cosGoc) * 180.0 / PI;
    // Snap ve 0 va 180 voi nguong 1e-4 do:
    // acos(1 - 2.2e-17) ~ 1.2e-6 do nen dung nguong lon hon chut de quet duoc
    if (goc < 1e-4) goc = 0.0;
    if (goc > 180.0 - 1e-4)  goc = 180.0;
    return goc;
}

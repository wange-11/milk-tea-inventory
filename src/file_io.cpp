#include "../include/product.h"

#include <fstream>
#include <iomanip>
#include <sstream>

// 单价格式化为固定两位小数，用于保存与统计输出
std::string formatPrice(double price) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << price;
    return oss.str();
}

// 数据文件是否存在且能打开；空文件同样算存在
bool fileExists(const std::string& path) {
    std::ifstream in(path);
    return in.good();
}

// 解析并校验一行：编号 名称 单价 库存
// 只做单行格式校验，不查重、不跳过注释行，那两件事由 loadFromFile 负责
bool parseLine(const std::string& line, Product& p) {
    std::istringstream iss(line);
    int id = 0;
    int stock = 0;
    double price = 0.0;
    std::string name;
    std::string extra;

    // 1) 四个字段必须全部读到，少一个就判失败
    if (!(iss >> id >> name >> price >> stock)) return false;

    // 2) 字段多于四个也要拒绝，避免 4 个之后的脏数据被静默丢弃
    if (iss >> extra) return false;

    // 3) 取值范围：编号必须大于 0，单价与库存不能为负
    if (id <= 0 || price < 0 || stock < 0) return false;

    // 4) 名称按 UTF-8 字符数计长度，一个汉字算一个字符
    //    UTF-8 续字节满足 (byte & 0xC0) == 0x80，只有首字节才计入字符数
    int chars = 0;
    for (size_t i = 0; i < name.size(); ++i) {
        if ((static_cast<unsigned char>(name[i]) & 0xC0) != 0x80) ++chars;
    }
    if (chars == 0 || chars > 20) return false;

    p.id = id;
    p.name = name;
    p.price = price;
    p.stock = stock;
    return true;
}

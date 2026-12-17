#include "../include/product.h"

#include <fstream>
#include <iomanip>
#include <iostream>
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

// 逐行加载数据文件，返回成功加载的条数；文件打不开返回 -1
// 空行与 # 注释行静默跳过；格式错误与重复编号逐行提示行号后跳过
int loadFromFile(LinkList head, const std::string& path) {
    std::ifstream in(path);
    if (!in) return -1;

    std::string line;
    int loaded = 0;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;

        // 去掉 Windows 换行残留的回车符
        if (!line.empty() && line.back() == '\r') line.pop_back();

        // 空行与 # 注释行静默跳过，不占提示
        const size_t start = line.find_first_not_of(" \t");
        if (start == std::string::npos || line[start] == '#') continue;

        Product p;
        if (!parseLine(line, p)) {
            std::cout << "第 " << lineNo << " 行格式有误，已跳过\n";
            continue;
        }

        // 查重放在这里而不是 parseLine，因为只有整张表才知道编号是否已存在
        if (findById(head, p.id)) {
            std::cout << "第 " << lineNo << " 行编号 " << p.id << " 重复，已跳过\n";
            continue;
        }

        insertTail(head, p);
        ++loaded;
    }
    return loaded;
}

// 覆盖写入数据文件：每个数据结点一行，单价用 formatPrice 固定两位小数
// 从 head->next 开始遍历，哨兵头结点不写入
bool saveToFile(LinkList head, const std::string& path) {
    std::ofstream out(path);
    if (!out) return false;

    for (Node* p = head->next; p; p = p->next) {
        out << p->data.id << ' '
            << p->data.name << ' '
            << formatPrice(p->data.price) << ' '
            << p->data.stock << '\n';
    }

    out.close();
    return !out.fail();
}

// 把原文件按字节复制为 .bak；二进制方式避免换行符被改写
// 用显式 read/write 循环而不是 out << in.rdbuf()：
// rdbuf 遇到 0 字节文件时一个字符都没写入，会给目标流置 failbit，导致空表备份被误判失败
bool backupFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;

    std::ofstream out(path + ".bak", std::ios::binary);
    if (!out) return false;

    char buf[4096];
    while (in) {
        in.read(buf, sizeof(buf));
        const std::streamsize n = in.gcount();
        if (n > 0) out.write(buf, n);
    }

    out.close();
    return !out.fail();
}

// 先备份再清空重读；备份失败时直接返回，不动链表里的数据
bool reloadFromFile(LinkList head, const std::string& path) {
    if (!fileExists(path)) return false;
    if (!backupFile(path)) return false;

    clearList(head);
    return loadFromFile(head, path) >= 0;
}

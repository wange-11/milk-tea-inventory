#include "../include/product.h"

#include <iostream>
#include <sstream>
#include <string>

// 输入流是否已结束，防止 EOF 之后 continue 造成死循环
bool isInputClosed() {
    return std::cin.eof() || std::cin.fail();
}

// 读一整行，去掉 Windows 换行残留的回车符；输入流结束返回 false
bool readLine(std::string& line) {
    if (!std::getline(std::cin, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

// 带范围校验的整数输入：先整行读入再解析，输入流结束返回 false
bool readInt(const std::string& prompt, int min, int max, int& value) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!readLine(line)) return false;

        std::istringstream iss(line);
        int v = 0;
        char extra = 0;
        // 必须读到整数且后面没有多余字符，且落在 [min, max] 区间内
        if ((iss >> v) && !(iss >> extra) && v >= min && v <= max) {
            value = v;
            return true;
        }
        std::cout << "【失败】输入无效，请输入 " << min << " 到 " << max << " 之间的整数\n";
    }
}

// 带范围校验的小数输入
bool readDouble(const std::string& prompt, double min, double max, double& value) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!readLine(line)) return false;

        std::istringstream iss(line);
        double v = 0.0;
        char extra = 0;
        if ((iss >> v) && !(iss >> extra) && v >= min && v <= max) {
            value = v;
            return true;
        }
        std::cout << "【失败】输入无效，请输入 " << min << " 到 " << max << " 之间的数值\n";
    }
}

// 名称输入：非空、不含空格与制表符、按 UTF-8 字符数不超过 20
bool readName(const std::string& prompt, std::string& name) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!readLine(line)) return false;

        int chars = 0;
        bool hasSpace = false;
        for (size_t i = 0; i < line.size(); ++i) {
            const unsigned char c = static_cast<unsigned char>(line[i]);
            if (c == ' ' || c == '\t') hasSpace = true;
            // UTF-8 续字节不计入字符数，一个汉字算一个字符
            if ((c & 0xC0) != 0x80) ++chars;
        }
        if (chars > 0 && chars <= 20 && !hasSpace) {
            name = line;
            return true;
        }
        std::cout << "【失败】名称需非空、不含空格、不超过 20 个字符\n";
    }
}

// 是 / 否确认：与接口说明一致——接受 y/Y 为是，其余一律为否；输入流结束按“否”处理
// 提示语若已以冒号结尾（如 crud 的“（y 确认，其余取消）：”），不再追加“（y/n）：”，避免出现两个冒号
bool askYesNo(const std::string& prompt) {
    std::cout << prompt;
    const bool endsWithColon =
        (!prompt.empty() && prompt.back() == ':') ||
        (prompt.size() >= 3 && prompt.compare(prompt.size() - 3, 3, "：") == 0);
    if (!endsWithColon) std::cout << "（y/n）：";

    std::string line;
    if (!readLine(line)) return false;

    if (!line.empty()) {
        const char c = line[0];
        if (c == 'y' || c == 'Y') return true;
    }
    return false;
}

// 暂停：等待用户按回车再继续
void pauseScreen() {
    std::cout << "按回车键继续...";
    std::string line;
    readLine(line);
}

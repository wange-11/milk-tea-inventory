#include "../include/product.h"

#include <iostream>
#include <sstream>
#include <string>

// 输入流是否已结束：EOF 或 fail 都算结束，供主循环与各业务判断，
// 防止输入关闭后反复重试造成死循环
bool isInputClosed() {
    return std::cin.eof() || std::cin.fail();
}

// 读一整行：统一用 getline 取行，避免 cin>> 与 getline 混用残留换行；
// 去掉 Windows 换行残留的 \r，输入结束返回 false
bool readLine(std::string& line) {
    if (!std::getline(std::cin, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

// 带范围校验的整数输入：整行读取再用 istringstream 解析，
// 拒绝多余字符（如 "5abc"、"5 6"），并校验 [min,max] 区间；
// 非法时提示重输，输入结束返回 false 交由上层安全退出
bool readInt(const std::string& prompt, int min, int max, int& value) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!readLine(line)) return false;
        std::istringstream iss(line);
        int v = 0;
        char extra = '\0';
        if ((iss >> v) && !(iss >> extra) && v >= min && v <= max) {
            value = v;
            return true;
        }
        std::cout << "【失败】输入无效，请输入 " << min << " 到 " << max << " 之间的整数\n";
    }
}

// 带范围校验的小数输入：解析与校验方式同 readInt，区间为 [min,max]
bool readDouble(const std::string& prompt, double min, double max, double& value) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!readLine(line)) return false;
        std::istringstream iss(line);
        double v = 0.0;
        char extra = '\0';
        if ((iss >> v) && !(iss >> extra) && v >= min && v <= max) {
            value = v;
            return true;
        }
        std::cout << "【失败】输入无效，请输入 " << min << " 到 " << max << " 之间的数值\n";
    }
}

// 名称输入：非空、不含空格/制表符、不超过 20 个字符；
// 长度按 UTF-8 字符数计（一个汉字算一个字符），与数据文件校验一致：
// 续字节满足 (byte & 0xC0) == 0x80，只有首字节才计入字符数
bool readName(const std::string& prompt, std::string& name) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!readLine(line)) return false;
        int chars = 0;
        bool hasSpace = false;
        for (size_t i = 0; i < line.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(line[i]);
            if (c == ' ' || c == '\t') hasSpace = true;
            if ((c & 0xC0) != 0x80) ++chars;
        }
        if (chars > 0 && chars <= 20 && !hasSpace) {
            name = line;
            return true;
        }
        std::cout << "【失败】名称需非空、不含空格、不超过 20 个字符\n";
    }
}

// 是/否确认：取行首字符判断 y/Y 或 n/N，其余提示重输；
// 输入结束按"否"处理，避免删除/退出等确认在 EOF 后误判为同意
bool askYesNo(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt << "（y/n）：";
        if (!readLine(line)) return false;
        if (!line.empty()) {
            char c = line[0];
            if (c == 'y' || c == 'Y') return true;
            if (c == 'n' || c == 'N') return false;
        }
        std::cout << "【失败】请输入 y 或 n\n";
    }
}

// 暂停等待回车：让用户看清当前结果再清屏重绘菜单；输入结束直接返回
void pauseScreen() {
    std::cout << "按回车键继续...";
    std::string line;
    readLine(line);
}

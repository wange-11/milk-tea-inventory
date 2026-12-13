// ============================================================
// display.cpp —— 模块二：输出呈现（负责人：年国航）
// 职责：清屏、成功/失败提示、表头、单条商品行、全表打印。
// 依赖：只依赖链表核心接口（product.h），不调用文件与输入模块，
//       保证分层方向自上而下，不产生同层依赖。
// 说明：控制台里一个汉字占 2 列，直接用 setw 按字节数对齐会错位，
//       因此本文件按 UTF-8 显示宽度手工补空格实现列对齐。
// ============================================================

#include "../include/product.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

// 列宽常量，单位是控制台显示列（一个汉字占 2 列）
const int W_ID    = 6;   // 编号列
const int W_NAME  = 40;  // 商品名列：名称上限 20 个字符，全汉字时占 40 列，
                         // 取 40 保证任何合法名称都不会把表格挤错位
const int W_PRICE = 10;  // 单价列
const int W_STOCK = 8;   // 库存列

// 计算 UTF-8 字符串的控制台显示宽度：
// 三/四字节字符（汉字、全角符号等）占 2 列，其余占 1 列
int displayWidth(const std::string& s) {
    int w = 0;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        int len, cols;
        if (c < 0x80)      { len = 1; cols = 1; }  // ASCII
        else if (c < 0xE0) { len = 2; cols = 1; }  // 双字节字符
        else if (c < 0xF0) { len = 3; cols = 2; }  // 汉字等三字节字符
        else               { len = 4; cols = 2; }  // 四字节字符
        w += cols;
        i += static_cast<size_t>(len);
    }
    return w;
}

// 左对齐：右侧补空格到目标显示宽度；超宽时原样返回，不截断数据
std::string padRight(const std::string& s, int width) {
    int pad = width - displayWidth(s);
    return pad > 0 ? s + std::string(static_cast<size_t>(pad), ' ') : s;
}

// 右对齐：左侧补空格到目标显示宽度，用于数值列
std::string padLeft(const std::string& s, int width) {
    int pad = width - displayWidth(s);
    return pad > 0 ? std::string(static_cast<size_t>(pad), ' ') + s : s;
}

}  // namespace

// 清屏：Windows 用 cls，其他平台用 clear，供主菜单循环调用
void clearScreen() {
#ifdef _WIN32
    (void)std::system("cls");
#else
    (void)std::system("clear");
#endif
}

// 统一的成功/失败提示：全系统所有操作结果都经这里输出，
// ok 为 true 打【成功】，否则打【失败】，保证 10 项功能提示风格一致
void showTip(bool ok, const std::string& msg) {
    std::cout << (ok ? "【成功】" : "【失败】") << msg << std::endl;
}

// 打印表头与分隔线：列宽与 printProduct 完全一致，两者配套使用
void printHeader() {
    std::cout << padRight("编号", W_ID)
              << padRight("商品名", W_NAME)
              << padLeft("单价", W_PRICE)
              << padLeft("库存", W_STOCK) << std::endl;
    std::cout << std::string(static_cast<size_t>(W_ID + W_NAME + W_PRICE + W_STOCK), '-')
              << std::endl;
}

// 打印单条商品行：编号、名称左对齐，单价、库存右对齐；
// 单价固定两位小数，与文件保存格式（formatPrice）保持一致
void printProduct(const Product& p) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << p.price;
    std::cout << padRight(std::to_string(p.id), W_ID)
              << padRight(p.name, W_NAME)
              << padLeft(oss.str(), W_PRICE)
              << padLeft(std::to_string(p.stock), W_STOCK) << std::endl;
}

// 打印全表：先判空表，空表给友好提示而不是打一个空表头（措辞与接口说明一致）；
// 非空表沿单链表逐结点打印，遍历不修改链表
void printList(LinkList head) {
    if (isEmpty(head)) {
        std::cout << "（当前没有商品）" << std::endl;
        return;
    }
    printHeader();
    for (Node* p = head->next; p; p = p->next) {
        printProduct(p->data);
    }
}

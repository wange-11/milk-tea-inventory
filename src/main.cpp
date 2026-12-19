#include "../include/product.h"

#ifdef _WIN32
#include <io.h>
#endif
#include <cstdlib>
#include <iostream>
#include <string>

// 打印主菜单
void showMainMenu() {
    std::cout << "\n================== 奶茶店商品库存管理系统 ==================\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << "  1 查询商品      2 增加商品\n";
    std::cout << "  3 删除商品      4 修改商品\n";
    std::cout << "  5 排序商品      6 统计信息\n";
    std::cout << "  7 低库存预警    8 保存到文件\n";
    std::cout << "  9 重新加载文件  0 退出系统\n";
    std::cout << "==========================================================\n";
}

// 主循环：打印菜单、读选择、分发到各模块，退出时处理未保存修改
void runSystem(LinkList head, const std::string& path) {
    bool dirty = false;              // 是否有未保存的修改

    while (true) {
        showMainMenu();

        int choice = -1;
        if (!readInt("请选择功能（0-9）：", 0, 9, choice)) {
            break;                   // 输入流结束，安全退出，避免死循环
        }

        switch (choice) {
            case 1:
                menuQuery(head);
                break;
            case 2:
                addProduct(head, dirty);
                break;
            case 3:
                deleteProduct(head, dirty);
                break;
            case 4:
                updateProduct(head, dirty);
                break;
            case 5:
                menuSort(head, dirty);
                break;
            case 6:
                menuStat(head);
                break;
            case 7:
                lowStockAlert(head);
                break;
            case 8:
                if (saveToFile(head, path)) {
                    dirty = false;
                    showTip(true, "已保存到 " + path);
                } else {
                    showTip(false, "保存失败，请检查文件路径");
                }
                break;
            case 9:
                if (reloadFromFile(head, path)) {
                    dirty = false;
                    showTip(true, "已重新加载 " + path + "，原文件备份为 .bak");
                } else {
                    showTip(false, "重新加载失败");
                }
                break;
            case 0:
                if (dirty && askYesNo("有未保存的修改，是否保存到文件？")) {
                    if (saveToFile(head, path)) {
                        showTip(true, "已保存");
                    } else {
                        showTip(false, "保存失败");
                    }
                }
                std::cout << "感谢使用，再见！\n";
                return;
        }

        if (isInputClosed()) {
            break;                   // 输入流结束，别让 pauseScreen 卡死
        }
        pauseScreen();
        clearScreen();
    }
}

int main() {
#ifdef _WIN32
    // 只有交互式控制台才切代码页；标准输入被重定向或走管道时，system("chcp ...") 会把输入吞掉
    if (_isatty(_fileno(stdin))) {
        std::system("chcp 65001 > nul");
    }
#endif

    std::cout << "欢迎使用奶茶店商品库存管理系统\n";
    std::cout << "请输入数据文件路径（直接回车使用 data/products.txt）：";

    std::string path;
    if (!readLine(path) || path.empty()) {
        path = "data/products.txt";
    }

    LinkList head = createList();
    int loaded = loadFromFile(head, path);
    if (loaded < 0) {
        showTip(false, "文件 " + path + " 打不开，从空表开始");
    } else {
        showTip(true, "已加载 " + std::to_string(loaded) + " 种商品");
    }

    runSystem(head, path);

    destroyList(head);
    return 0;
}

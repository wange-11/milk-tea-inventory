// ============================================================
// crud.cpp —— 模块四：业务操作（负责人：年国航）
// 职责：查询、增加、删除、修改四类交互业务。
// 依赖：链表核心（查找/判空/计数）、输出呈现（表格与提示）、
//       键盘输入（readInt 等，接口已在 product.h 冻结）。
// 进度：按方案阶段化实现——12/11 交付 queryById、queryAll；
//       12/13 补齐 queryByName/queryByStockRange/menuQuery，查询完整；
//       addProduct/deleteProduct/updateProduct 于 12/14-12/15 补齐。
// ============================================================

#include "../include/product.h"

#include <climits>
#include <iostream>
#include <string>

// 按编号精确查询：读入编号 -> findById 定位结点 -> 打印单条。
// 编号必须大于 0；输入失败（含输入流关闭）时给失败提示并安全返回，
// 不会进入重试死循环。查询是只读操作，不改动链表、不置 dirty。
void queryById(LinkList head) {
    int id = 0;
    if (!readInt("请输入要查询的商品编号：", 1, INT_MAX, id)) {
        showTip(false, "输入无效或已关闭，取消查询");
        return;
    }
    Node* node = findById(head, id);
    if (!node) {
        showTip(false, "未找到编号为 " + std::to_string(id) + " 的商品");
        return;
    }
    printHeader();
    printProduct(node->data);
    showTip(true, "查询成功，商品编号 " + std::to_string(id));
}

// 显示全部商品：空表给失败提示引导先增加商品；
// 非空表打印全表并附记录条数，方便店员核对总量。
// 同样是只读操作，不改动链表、不置 dirty。
void queryAll(LinkList head) {
    if (isEmpty(head)) {
        showTip(false, "当前没有任何商品记录，请先增加商品");
        return;
    }
    printList(head);
    showTip(true, "共 " + std::to_string(listLength(head)) + " 条商品记录");
}

// 按名称模糊查询：readName 读关键字（非空、无空格、≤20 字符），
// findByNameLike 返回命中总数并把前 cap 个结点写入数组。
// 先取总数再输出：无命中不打空表头；命中超过数组容量时只打前 cap 条
// 并注明总数，绝不越界读数组。只读操作，不置 dirty。
void queryByName(LinkList head) {
    std::string key;
    if (!readName("请输入要查询的商品名关键字（支持部分匹配）：", key)) {
        showTip(false, "输入无效或已关闭，取消查询");
        return;
    }
    const int CAP = 100;                 // 结果数组容量，单店商品量级远小于此
    Node* results[CAP];
    int n = findByNameLike(head, key, results, CAP);
    if (n == 0) {
        showTip(false, "未找到名称包含「" + key + "」的商品");
        return;
    }
    printHeader();
    int shown = (n < CAP) ? n : CAP;
    for (int i = 0; i < shown; ++i) {
        printProduct(results[i]->data);
    }
    if (n > CAP) {
        std::cout << "（命中 " << n << " 条，仅显示前 " << CAP << " 条）" << std::endl;
    }
    showTip(true, "共找到 " + std::to_string(n) + " 条名称包含「" + key + "」的商品");
}

// 按库存区间查询：先读下限，再读上限（上限最小值取下限，readInt 保证
// 不会出现下限大于上限）。先遍历计数再输出，无命中不打空表头。
// 区间两端都含（闭区间），只读操作，不置 dirty。
void queryByStockRange(LinkList head) {
    int lo = 0, hi = 0;
    if (!readInt("请输入库存下限（不小于 0）：", 0, INT_MAX, lo)) {
        showTip(false, "输入无效或已关闭，取消查询");
        return;
    }
    if (!readInt("请输入库存上限（不小于 " + std::to_string(lo) + "）：", lo, INT_MAX, hi)) {
        showTip(false, "输入无效或已关闭，取消查询");
        return;
    }
    int count = 0;
    for (Node* p = head->next; p; p = p->next) {
        if (p->data.stock >= lo && p->data.stock <= hi) ++count;
    }
    if (count == 0) {
        showTip(false, "未找到库存在 [" + std::to_string(lo) + ", " +
                       std::to_string(hi) + "] 内的商品");
        return;
    }
    printHeader();
    for (Node* p = head->next; p; p = p->next) {
        if (p->data.stock >= lo && p->data.stock <= hi) printProduct(p->data);
    }
    showTip(true, "共找到 " + std::to_string(count) + " 条库存在 [" +
                  std::to_string(lo) + ", " + std::to_string(hi) + "] 内的商品");
}

// 查询子菜单：循环展示四种查询方式，选 0 返回主菜单。
// 每次查询后暂停让用户看清结果，再清屏重绘子菜单；
// 输入流结束时立即安全返回，绝不进入死循环（与主循环同一套防护）。
// 查询不修改数据，全程不置 dirty。
void menuQuery(LinkList head) {
    while (true) {
        std::cout << "\n-------- 查询商品 --------\n";
        std::cout << "  1 按编号查询\n";
        std::cout << "  2 按名称查询（部分匹配）\n";
        std::cout << "  3 按库存区间查询\n";
        std::cout << "  4 显示全部商品\n";
        std::cout << "  0 返回主菜单\n";
        std::cout << "--------------------------\n";

        int choice = -1;
        if (!readInt("请选择查询方式（0-4）：", 0, 4, choice)) {
            return;                      // 输入流结束，安全返回
        }
        if (choice == 0) return;

        switch (choice) {
            case 1: queryById(head);         break;
            case 2: queryByName(head);       break;
            case 3: queryByStockRange(head); break;
            case 4: queryAll(head);          break;
        }

        if (isInputClosed()) return;       // EOF 后别让 pauseScreen 卡死
        pauseScreen();
        clearScreen();
    }
}

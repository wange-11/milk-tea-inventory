// ============================================================
// crud.cpp —— 模块四：业务操作（负责人：年国航）
// 职责：查询、增加、删除、修改四类交互业务。
// 依赖：链表核心（查找/判空/计数）、输出呈现（表格与提示）、
//       键盘输入（readInt 等，接口已在 product.h 冻结）。
// 进度：按方案阶段化实现——12/11 交付 queryById、queryAll；
//       12/13 补齐 queryByName/queryByStockRange/menuQuery，查询完整；
//       12/14-12/15 交付 addProduct/deleteProduct/updateProduct，本文件完整。
// ============================================================

#include "../include/product.h"

#include <cfloat>
#include <climits>
#include <iomanip>
#include <iostream>
#include <sstream>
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

// 增加商品：依次读编号、名称、单价、库存，全部合法才尾插。
// 编号唯一性由本函数负责（insertTail 不查重）：先 findById 预检，
// 重复直接失败返回，绝不插入。成功后置 dirty，提醒主循环退出前保存。
void addProduct(LinkList head, bool& dirty) {
    int id = 0;
    if (!readInt("请输入新商品编号（大于 0）：", 1, INT_MAX, id)) {
        showTip(false, "输入无效或已关闭，取消增加");
        return;
    }
    if (findById(head, id) != nullptr) {
        showTip(false, "编号 " + std::to_string(id) + " 已存在，增加失败");
        return;
    }
    std::string name;
    if (!readName("请输入商品名（非空、无空格、不超过 20 字符）：", name)) {
        showTip(false, "输入无效或已关闭，取消增加");
        return;
    }
    double price = 0.0;
    if (!readDouble("请输入单价（不小于 0）：", 0.0, DBL_MAX, price)) {
        showTip(false, "输入无效或已关闭，取消增加");
        return;
    }
    int stock = 0;
    if (!readInt("请输入库存（不小于 0）：", 0, INT_MAX, stock)) {
        showTip(false, "输入无效或已关闭，取消增加");
        return;
    }
    insertTail(head, Product{id, name, price, stock});
    dirty = true;
    showTip(true, "已增加商品「" + name + "」（编号 " + std::to_string(id) + "）");
}

// 删除商品：按编号定位后先展示商品，再二次确认，防止误删。
// 确认后才调 deleteById 并置 dirty；取消或 EOF 都不动链表。
// 注意：deleteById 会释放结点，商品名必须在删除前取出，删后不得再读结点。
void deleteProduct(LinkList head, bool& dirty) {
    int id = 0;
    if (!readInt("请输入要删除的商品编号：", 1, INT_MAX, id)) {
        showTip(false, "输入无效或已关闭，取消删除");
        return;
    }
    Node* node = findById(head, id);
    if (!node) {
        showTip(false, "未找到编号为 " + std::to_string(id) + " 的商品，无法删除");
        return;
    }
    std::cout << "即将删除的商品：" << std::endl;
    printHeader();
    printProduct(node->data);
    if (!askYesNo("确认删除该商品吗？（y 确认，其余取消）：")) {
        showTip(false, "已取消删除，商品未改动");
        return;
    }
    std::string name = node->data.name;  // 先留名：结点马上被释放，删后再读就是悬空指针
    deleteById(head, id);
    dirty = true;
    showTip(true, "已删除商品「" + name + "」（编号 " + std::to_string(id) + "）");
}

// 修改商品：编号定位后逐项修改（名称/单价/库存），编号不可改。
// 循环询问修改哪一项，可反复改多项，选 0 结束；每改成功一项置 dirty。
// 中途 EOF 立即返回，已改的项保留（dirty 不回退）。
void updateProduct(LinkList head, bool& dirty) {
    int id = 0;
    if (!readInt("请输入要修改的商品编号：", 1, INT_MAX, id)) {
        showTip(false, "输入无效或已关闭，取消修改");
        return;
    }
    Node* node = findById(head, id);
    if (!node) {
        showTip(false, "未找到编号为 " + std::to_string(id) + " 的商品，无法修改");
        return;
    }
    Product& p = node->data;             // 直接引用结点数据域，改的就是链表里的商品
    std::cout << "当前商品信息（编号不可修改）：" << std::endl;
    printHeader();
    printProduct(p);

    while (true) {
        std::cout << "\n可修改项：1 商品名  2 单价  3 库存  0 结束修改" << std::endl;
        int item = -1;
        if (!readInt("请选择要修改的项（0-3）：", 0, 3, item)) {
            showTip(false, "输入无效或已关闭，结束修改");
            return;
        }
        if (item == 0) break;

        if (item == 1) {
            std::string name;
            if (!readName("请输入新商品名：", name)) {
                showTip(false, "输入无效或已关闭，结束修改");
                return;
            }
            p.name = name;
            dirty = true;
            showTip(true, "商品名已改为「" + name + "」");
        } else if (item == 2) {
            double price = 0.0;
            if (!readDouble("请输入新单价（不小于 0）：", 0.0, DBL_MAX, price)) {
                showTip(false, "输入无效或已关闭，结束修改");
                return;
            }
            p.price = price;
            dirty = true;
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(2) << price;
            showTip(true, "单价已改为 " + oss.str());
        } else if (item == 3) {
            int stock = 0;
            if (!readInt("请输入新库存（不小于 0）：", 0, INT_MAX, stock)) {
                showTip(false, "输入无效或已关闭，结束修改");
                return;
            }
            p.stock = stock;
            dirty = true;
            showTip(true, "库存已改为 " + std::to_string(stock));
        }
        std::cout << "修改后的商品：" << std::endl;
        printHeader();
        printProduct(p);
    }
    showTip(true, "修改结束，编号 " + std::to_string(id) + " 的商品信息已更新");
}

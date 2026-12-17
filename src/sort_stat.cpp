#include "../include/product.h"

#include <iostream>

// ===================== 比较函数 =====================
// 比较函数约定：a 应排在 b 前面时返回 true（升序语义）。
// 降序不另写比较函数，由 sortList 的 ascending 参数翻转判定。

bool cmpById(const Product& a, const Product& b) {
    return a.id < b.id;
}

bool cmpByName(const Product& a, const Product& b) {
    return a.name < b.name;
}

bool cmpByPrice(const Product& a, const Product& b) {
    return a.price < b.price;
}

bool cmpByStock(const Product& a, const Product& b) {
    return a.stock < b.stock;
}

// ===================== 链表插入排序 =====================
// 思路：把原链表的结点逐个"摘"下来，插进一条已经有序的新链表 sorted 中。
// 只重连 next 指针，不交换 data 域；原头结点 head 保持不变。
//
// 参数：
//   head      —— 带头结点的单链表头指针
//   cmp       —— 比较函数，cmp(a, b) 为 true 表示 a 应排在 b 前
//   ascending —— true 升序，false 降序
void sortList(LinkList head, Compare cmp, bool ascending) {
    // 空表或只有一个结点，不需要排序
    if (!head || !head->next || !head->next->next) {
        return;
    }

    Node* sorted = nullptr;   // 已排好序的新链表（不带头结点）
    Node* cur = head->next;   // 待处理的结点

    while (cur != nullptr) {
        Node* next = cur->next;      // 先记住下一个，稍后再处理

        // 判断 cur 是否应该插到 sorted 的最前面
        bool putFirst = (sorted == nullptr);
        if (!putFirst) {
            if (ascending) {
                putFirst = cmp(cur->data, sorted->data);
            } else {
                putFirst = cmp(sorted->data, cur->data);
            }
        }

        if (putFirst) {
            cur->next = sorted;
            sorted = cur;
        } else {
            // 在 sorted 中找插入位置：p 指向插入点的前一个结点
            Node* p = sorted;
            while (p->next != nullptr) {
                bool stop;
                if (ascending) {
                    stop = cmp(cur->data, p->next->data);
                } else {
                    stop = cmp(p->next->data, cur->data);
                }
                if (stop) {
                    break;
                }
                p = p->next;
            }
            // 把 cur 插到 p 后面
            cur->next = p->next;
            p->next = cur;
        }

        cur = next;                  // 继续处理下一个待排结点
    }

    head->next = sorted;             // 把排好的链表接回原来的头结点后面
}

// ===================== 排序子菜单 =====================
// 让用户选择排序字段（编号/名称/单价/库存）与升降序，调用 sortList 完成排序。
// 参数：
//   head  —— 带头结点的单链表头指针
//   dirty —— 未保存标记，排序改变了链表顺序，成功后置为 true
void menuSort(LinkList head, bool& dirty) {
    // 空表直接提示，避免进入无意义的子菜单
    if (isEmpty(head)) {
        showTip(false, "当前没有商品，无法排序");
        return;
    }

    std::cout << "\n-- 排序商品 --\n";
    std::cout << "1 按编号   2 按名称   3 按单价   4 按库存   0 返回\n";

    int field = 0;
    if (!readInt("请选择排序字段（0-4）：", 0, 4, field)) {
        return;                       // 输入结束
    }
    if (field == 0) {
        return;                       // 返回主菜单
    }

    int order = 0;
    if (!readInt("1 升序   2 降序，请选择：", 1, 2, order)) {
        return;
    }

    Compare cmp = nullptr;
    if (field == 1) {
        cmp = cmpById;
    } else if (field == 2) {
        cmp = cmpByName;
    } else if (field == 3) {
        cmp = cmpByPrice;
    } else {
        cmp = cmpByStock;
    }

    sortList(head, cmp, order == 1);
    dirty = true;                     // 排序改变了数据顺序，标记为未保存

    printList(head);
    showTip(true, "排序完成");
}

// ===================== 统计信息 =====================
// 一次遍历求全部统计量：种类数、库存总件数、库存总价值、平均单价、
// 缺货数，以及单价最高/最低、库存最多/最少的 4 个极值商品。
void menuStat(LinkList head) {
    if (isEmpty(head)) {
        showTip(false, "暂无商品，无法统计");
        return;
    }

    int count = 0;              // 种类数
    int totalStock = 0;         // 库存总件数
    int outOfStock = 0;         // 缺货商品数（stock == 0）
    double totalValue = 0.0;    // 库存总价值 = Σ 单价 × 库存
    double totalPrice = 0.0;    // 单价之和，用于求平均单价

    Node* maxPrice = nullptr;   // 单价最高的商品
    Node* minPrice = nullptr;   // 单价最低的商品
    Node* maxStock = nullptr;   // 库存最多的商品
    Node* minStock = nullptr;   // 库存最少的商品

    for (Node* p = head->next; p != nullptr; p = p->next) {
        ++count;
        totalStock += p->data.stock;
        totalValue += p->data.price * p->data.stock;
        totalPrice += p->data.price;
        if (p->data.stock == 0) {
            ++outOfStock;
        }
        if (maxPrice == nullptr || p->data.price > maxPrice->data.price) {
            maxPrice = p;
        }
        if (minPrice == nullptr || p->data.price < minPrice->data.price) {
            minPrice = p;
        }
        if (maxStock == nullptr || p->data.stock > maxStock->data.stock) {
            maxStock = p;
        }
        if (minStock == nullptr || p->data.stock < minStock->data.stock) {
            minStock = p;
        }
    }

    std::cout << "\n-- 统计信息 --\n";
    std::cout << "商品种类数：" << count << "\n";
    std::cout << "库存总件数：" << totalStock << "\n";
    std::cout << "库存总价值：" << formatPrice(totalValue) << "\n";
    std::cout << "平均单价  ：" << formatPrice(totalPrice / count) << "\n";
    std::cout << "缺货商品数：" << outOfStock << "\n";
    std::cout << "单价最高  ：" << maxPrice->data.name << "（" << formatPrice(maxPrice->data.price) << "）\n";
    std::cout << "单价最低  ：" << minPrice->data.name << "（" << formatPrice(minPrice->data.price) << "）\n";
    std::cout << "库存最多  ：" << maxStock->data.name << "（" << maxStock->data.stock << "）\n";
    std::cout << "库存最少  ：" << minStock->data.name << "（" << minStock->data.stock << "）\n";
    showTip(true, "统计完成");
}

// ===================== 低库存预警（特色功能） =====================
// 遍历单链表，列出所有库存小于 5 的商品；没有则提示“暂无低库存商品”。
void lowStockAlert(LinkList head) {
    const int LIMIT = 5;        // 低库存阈值
    int hit = 0;

    // 先数一遍是否有命中，避免表头打印了却没内容
    for (Node* p = head->next; p != nullptr; p = p->next) {
        if (p->data.stock < LIMIT) {
            ++hit;
        }
    }

    if (hit == 0) {
        showTip(true, "暂无低库存商品");
        return;
    }

    printHeader();
    for (Node* p = head->next; p != nullptr; p = p->next) {
        if (p->data.stock < LIMIT) {
            printProduct(p->data);
        }
    }
    showTip(true, "共 " + std::to_string(hit) + " 种低库存商品");
}

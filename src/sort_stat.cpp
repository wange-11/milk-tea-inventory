#include "../include/product.h"

// 排序统计模块（负责人：梁原昊）。按方案阶段化实现：
// 12/14 交付排序核心（4 个比较函数 + 链表插入排序 sortList）；
// menuSort 于 12/15、menuStat/lowStockAlert 于 12/17 补齐。

// 四个比较函数：a 应排在 b 前面时返回 true，供 sortList 按字段复用。
// 名称用 std::string 字典序（UTF-8 字节序即码点序），单价/库存按数值。
bool cmpById(const Product& a, const Product& b) { return a.id < b.id; }
bool cmpByName(const Product& a, const Product& b) { return a.name < b.name; }
bool cmpByPrice(const Product& a, const Product& b) { return a.price < b.price; }
bool cmpByStock(const Product& a, const Product& b) { return a.stock < b.stock; }

// 链表插入排序：把结点逐个摘下、按 cmp 重新挂接到已排序段，
// 全程只改 next 指针、不交换数据域，符合"手写链表操作"要求。
// ascending 为 true 升序、false 降序；相等元素保持原有先后（稳定）。
// 空表或仅头结点直接返回；排序后头结点 next 指向新的首结点。
void sortList(LinkList head, Compare cmp, bool ascending) {
    if (!head || !head->next) return;
    Node* sorted = nullptr;          // 已排序段的首结点
    Node* cur = head->next;          // 当前待插入结点
    while (cur) {
        Node* next = cur->next;      // 先存后继，摘下 cur 后还能继续遍历
        // cur 是否应成为已排序段的新首结点
        bool first = !sorted || (ascending ? cmp(cur->data, sorted->data)
                                           : cmp(sorted->data, cur->data));
        if (first) {
            cur->next = sorted;
            sorted = cur;
        } else {
            // 在已排序段里找插入点：p 停在第一个应排在 cur 之后的结点的前驱
            Node* p = sorted;
            while (p->next) {
                bool stop = ascending ? cmp(cur->data, p->next->data)
                                      : cmp(p->next->data, cur->data);
                if (stop) break;
                p = p->next;
            }
            cur->next = p->next;     // 把 cur 挂到 p 之后
            p->next = cur;
        }
        cur = next;
    }
    head->next = sorted;             // 头结点重新指向排序后的首结点
}

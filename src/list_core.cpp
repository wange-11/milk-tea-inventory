#include "../include/product.h"

// 创建空链表，返回哨兵头结点
LinkList createList() {
    Node* head = new Node;
    head->next = nullptr;
    return head;
}

// 按商品数据申请一个结点
Node* createNode(const Product& p) {
    Node* node = new Node;
    node->data = p;
    node->next = nullptr;
    return node;
}

// 尾插法追加商品
void insertTail(LinkList head, const Product& p) {
    Node* tail = head;
    while (tail->next) tail = tail->next;
    tail->next = createNode(p);
}

// 统计数据结点个数，不含头结点
int listLength(LinkList head) {
    int n = 0;
    for (Node* p = head->next; p; p = p->next) ++n;
    return n;
}

bool isEmpty(LinkList head) {
    return head->next == nullptr;
}

// 按编号精确查找，未找到返回 nullptr
Node* findById(LinkList head, int id) {
    for (Node* p = head->next; p; p = p->next)
        if (p->data.id == id) return p;
    return nullptr;
}

// 查找编号结点的前驱，删除时用它断链
Node* findPrevById(LinkList head, int id) {
    for (Node* p = head; p->next; p = p->next)
        if (p->next->data.id == id) return p;
    return nullptr;
}

// 按名称精确查找
Node* findByName(LinkList head, const std::string& name) {
    for (Node* p = head->next; p; p = p->next)
        if (p->data.name == name) return p;
    return nullptr;
}

// 名称包含 key 的结点写入 results，最多 cap 个，返回命中总数
int findByNameLike(LinkList head, const std::string& key, Node** results, int cap) {
    int n = 0;
    for (Node* p = head->next; p; p = p->next) {
        if (p->data.name.find(key) != std::string::npos) {
            if (n < cap) results[n] = p;
            ++n;
        }
    }
    return n;
}

// 按编号删除结点，调用前应确认编号存在
void deleteById(LinkList head, int id) {
    Node* prev = findPrevById(head, id);
    if (!prev) return;
    Node* target = prev->next;
    prev->next = target->next;
    delete target;
}

// 清空全部数据结点，保留头结点
void clearList(LinkList head) {
    Node* p = head->next;
    while (p) {
        Node* next = p->next;
        delete p;
        p = next;
    }
    head->next = nullptr;
}

// 释放整条链表并把头指针置空，防止悬空
void destroyList(LinkList& head) {
    if (!head) return;
    clearList(head);
    delete head;
    head = nullptr;
}

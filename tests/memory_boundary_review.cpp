#include "product.h"

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <new>
#include <sstream>
#include <string>

// 12/18 内存与边界复查：不修改被测源码，用全局分配计数观察真实链表操作。
// MinGW 环境没有 libasan，因此以 new/delete 配对计数验证泄漏与重复释放迹象；
// 指针关系由存活结点地址和 next 关系逐项断言。
namespace {
long long g_liveBlocks = 0;
long long g_allocCalls = 0;
long long g_freeCalls = 0;

class NullBuffer : public std::streambuf {
protected:
    int overflow(int ch) override { return ch; }
    int sync() override { return 0; }
};
}  // namespace

void* operator new(std::size_t size) {
    void* p = std::malloc(size == 0 ? 1 : size);
    if (!p) throw std::bad_alloc();
    ++g_liveBlocks;
    ++g_allocCalls;
    return p;
}

void operator delete(void* p) noexcept {
    if (!p) return;
    --g_liveBlocks;
    ++g_freeCalls;
    std::free(p);
}

void operator delete(void* p, std::size_t) noexcept {
    ::operator delete(p);
}

void* operator new[](std::size_t size) {
    return ::operator new(size);
}

void operator delete[](void* p) noexcept {
    ::operator delete(p);
}

void operator delete[](void* p, std::size_t) noexcept {
    ::operator delete(p);
}

int main() {
    int failed = 0;
    auto check = [&](bool ok, const char* message) {
        if (!ok) {
            std::cerr << "FAIL: " << message << " [live=" << g_liveBlocks << "]\n";
            ++failed;
        }
    };

    // 抑制被测业务函数的屏幕输出，并先热身一次输入/输出，排除首次初始化的分配噪声。
    NullBuffer sink;
    std::streambuf* originalOut = std::cout.rdbuf(&sink);
    std::streambuf* originalIn = std::cin.rdbuf();
    const long long beforeWarmup = g_liveBlocks;
    {
        LinkList warm = createList();
        insertTail(warm, {99, "warm", 1.0, 1});
        bool dirty = false;
        std::istringstream in("99\ny\n");
        std::cin.rdbuf(in.rdbuf());
        std::cin.clear();
        deleteProduct(warm, dirty);
        std::cin.rdbuf(originalIn);
        std::cin.clear();
        destroyList(warm);
        check(g_liveBlocks == beforeWarmup, "warmup returns every allocation");
    }

    long long base = g_liveBlocks;
    // 一、链表核心层：首、中、尾、唯一结点；删除后检查存活结点地址和链接关系。
    LinkList head = createList();
    check(g_liveBlocks == base + 1, "createList allocates exactly one sentinel");
    const Product items[] = {
        {1, "Alpha", 1.0, 1},
        {2, "Beta", 2.0, 2},
        {3, "Gamma", 3.0, 3},
        {4, "Delta", 4.0, 4},
    };
    for (const Product& item : items) insertTail(head, item);
    check(g_liveBlocks == base + 5, "four insertTail calls allocate four nodes");
    Node* a = head->next;
    Node* b = a->next;
    Node* c = b->next;
    Node* d = c->next;
    check(a && b && c && d && d->next == nullptr, "four original node links are intact");

    deleteById(head, 1);
    check(g_liveBlocks == base + 4, "deleting the first node frees one block");
    check(head->next == b && listLength(head) == 3 && findById(head, 1) == nullptr,
          "deleting the first node keeps head->next on the original second node");

    deleteById(head, 4);
    check(g_liveBlocks == base + 3, "deleting the tail frees one block");
    check(c->next == nullptr && listLength(head) == 2 && findById(head, 4) == nullptr,
          "deleting the tail writes nullptr to the surviving predecessor");

    deleteById(head, 3);
    check(g_liveBlocks == base + 2, "deleting the middle node frees one block");
    check(b->next == nullptr && listLength(head) == 1 && findById(head, 3) == nullptr,
          "deleting the middle node relinks predecessor to successor");

    deleteById(head, 2);
    check(g_liveBlocks == base + 1 && isEmpty(head),
          "deleting the only data node keeps the sentinel only");
    deleteById(head, 2);
    deleteById(head, 99);
    check(g_liveBlocks == base + 1 && isEmpty(head),
          "repeated or missing-id delete does not release anything again");

    insertTail(head, {10, "New", 6.0, 6});
    insertTail(head, {11, "Next", 7.0, 7});
    check(g_liveBlocks == base + 3 && listLength(head) == 2,
          "list remains usable after all boundary deletes");
    clearList(head);
    check(g_liveBlocks == base + 1 && isEmpty(head) && listLength(head) == 0,
          "clearList frees both surviving nodes but not the sentinel");
    insertTail(head, {12, "Again", 8.0, 8});
    check(listLength(head) == 1 && findById(head, 12) != nullptr,
          "insert works after clearList");
    destroyList(head);
    check(g_liveBlocks == base && head == nullptr, "destroyList frees all blocks and nulls the pointer");
    destroyList(head);
    check(g_liveBlocks == base && head == nullptr, "second destroyList on nullptr is safe");

    // 二、业务删除入口：仍走真实 deleteProduct，确认首/尾/取消/唯一结点路径。
    bool dirty = false;
    head = createList();
    for (const Product& item : items) insertTail(head, item);
    check(g_liveBlocks == base + 5, "second list starts with one sentinel and four nodes");
    a = head->next;
    b = a->next;
    c = b->next;
    d = c->next;

    {
        std::istringstream in("1\ny\n");
        std::cin.rdbuf(in.rdbuf());
        std::cin.clear();
        dirty = false;
        deleteProduct(head, dirty);
        std::cin.rdbuf(originalIn);
        std::cin.clear();
    }
    check(g_liveBlocks == base + 4, "deleteProduct of the first node frees exactly one block");
    check(dirty && head->next == b && findById(head, 1) == nullptr,
          "deleteProduct confirms, marks dirty, and relinks the original second node");

    {
        std::istringstream in("4\ny\n");
        std::cin.rdbuf(in.rdbuf());
        std::cin.clear();
        dirty = false;
        deleteProduct(head, dirty);
        std::cin.rdbuf(originalIn);
        std::cin.clear();
    }
    check(g_liveBlocks == base + 3 && c->next == nullptr && findById(head, 4) == nullptr,
          "deleteProduct of the tail clears the predecessor's next and frees one block");
    check(dirty, "tail deletion marks dirty");

    {
        std::istringstream in("2\nn\n");
        std::cin.rdbuf(in.rdbuf());
        std::cin.clear();
        dirty = false;
        deleteProduct(head, dirty);
        std::cin.rdbuf(originalIn);
        std::cin.clear();
    }
    check(g_liveBlocks == base + 3 && findById(head, 2) == b && !dirty,
          "declined deletion keeps the node alive and dirty unchanged");

    {
        std::istringstream in("2\ny\n");
        std::cin.rdbuf(in.rdbuf());
        std::cin.clear();
        dirty = false;
        deleteProduct(head, dirty);
        std::cin.rdbuf(originalIn);
        std::cin.clear();
    }
    check(g_liveBlocks == base + 2 && head->next == c && dirty,
          "deleting the current first node relinks the sentinel to the survivor");

    {
        std::istringstream in("3\ny\n");
        std::cin.rdbuf(in.rdbuf());
        std::cin.clear();
        dirty = false;
        deleteProduct(head, dirty);
        std::cin.rdbuf(originalIn);
        std::cin.clear();
    }
    check(g_liveBlocks == base + 1 && isEmpty(head) && dirty,
          "deleting the only remaining node via deleteProduct keeps only the sentinel");

    {
        std::istringstream in("99\n");
        std::cin.rdbuf(in.rdbuf());
        std::cin.clear();
        dirty = false;
        deleteProduct(head, dirty);
        std::cin.rdbuf(originalIn);
        std::cin.clear();
    }
    check(g_liveBlocks == base + 1 && isEmpty(head) && !dirty,
          "deleteProduct on a missing id does not allocate/free or mark dirty");

    insertTail(head, {20, "After", 9.0, 9});
    check(g_liveBlocks == base + 2 && listLength(head) == 1,
          "business delete sequence leaves a reusable list");
    destroyList(head);
    check(g_liveBlocks == base && head == nullptr,
          "destroyList after business deletes returns to baseline allocations");

    std::cout.rdbuf(originalOut);
    if (failed == 0) {
        std::cout << "All memory and boundary review checks passed.\n"
                  << "live_blocks_baseline=" << base
                  << " live_blocks_final=" << g_liveBlocks
                  << " new_calls=" << g_allocCalls
                  << " delete_calls=" << g_freeCalls << '\n';
    }
    return failed == 0 ? 0 : 1;
}

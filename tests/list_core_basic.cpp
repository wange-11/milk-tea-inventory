#include "product.h"

#include <iostream>
#include <string>

int main() {
    int failed = 0;
    auto check = [&](bool ok, const std::string& message) {
        if (!ok) {
            std::cerr << "FAIL: " << message << '\n';
            ++failed;
        }
    };

    LinkList head = createList();
    check(head != nullptr, "createList returns a head node");
    check(head->next == nullptr, "a new list has no data nodes");
    check(isEmpty(head), "a new list is empty");
    check(listLength(head) == 0, "a new list has length zero");

    Product first{1, "珍珠奶茶", 12.5, 50};
    Node* node = createNode(first);
    check(node != nullptr, "createNode returns a node");
    check(node->data.id == 1 && node->data.name == "珍珠奶茶",
          "createNode copies the product");
    check(node->data.price == 12.5 && node->data.stock == 50,
          "createNode copies price and stock");
    check(node->next == nullptr, "a new node has no successor");
    delete node;

    const Product items[] = {
        first,
        {2, "柠檬水", 8.0, 3},
        {3, "美式咖啡", 15.0, 20},
    };
    for (const Product& item : items) insertTail(head, item);

    check(!isEmpty(head), "the list is not empty after insertion");
    check(listLength(head) == 3, "three insertions produce three nodes");

    int index = 0;
    for (Node* p = head->next; p; p = p->next) {
        check(index < 3, "the chain ends after the inserted nodes");
        if (index < 3) {
            check(p->data.id == items[index].id, "tail insertion preserves order");
            check(p->data.name == items[index].name, "node data matches the input");
        }
        ++index;
    }
    check(index == 3, "the traversal visits every inserted node");

    destroyList(head);
    if (failed == 0) std::cout << "All basic list tests passed.\n";
    return failed == 0 ? 0 : 1;
}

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
    deleteById(head, 1);
    check(isEmpty(head), "deleting from an empty list changes nothing");
    clearList(head);
    check(isEmpty(head), "clearing an empty list keeps it usable");
    insertTail(head, {1, "珍珠奶茶", 12.5, 50});
    check(listLength(head) == 1, "the head node survives clearList");
    clearList(head);

    const Product items[] = {
        {1, "珍珠奶茶", 12.5, 50},
        {2, "柠檬水", 8.0, 3},
        {3, "芋圆奶茶", 14.0, 0},
        {4, "珍珠奶绿", 13.0, 8},
    };
    for (const Product& item : items) insertTail(head, item);
    Node* nodes[4] = {};
    int count = 0;
    for (Node* p = head->next; p && count < 4; p = p->next)
        nodes[count++] = p;
    check(count == 4, "the test fixture contains four nodes");

    deleteById(head, 1);
    check(listLength(head) == 3, "deleting the first node shortens the list");
    check(findById(head, 1) == nullptr, "the deleted id is gone");
    check(head->next == nodes[1], "deleting the first node relinks head");

    deleteById(head, 3);
    check(listLength(head) == 2, "deleting a middle node shortens the list");
    check(nodes[1]->next == nodes[3], "deleting a middle node relinks its predecessor");

    deleteById(head, 4);
    check(listLength(head) == 1, "deleting the last node shortens the list");
    check(nodes[1]->next == nullptr, "deleting the last node leaves a null tail");

    deleteById(head, 2);
    check(isEmpty(head), "deleting the remaining node empties the list");
    deleteById(head, 2);
    check(isEmpty(head), "repeated delete of the same id is a no-op");
    deleteById(head, 99);
    check(isEmpty(head), "deleting a missing id is a no-op");

    insertTail(head, items[0]);
    insertTail(head, items[1]);
    clearList(head);
    check(isEmpty(head) && listLength(head) == 0, "clearList removes every data node");
    insertTail(head, items[2]);
    check(listLength(head) == 1 && findById(head, 3) != nullptr,
          "the list stays usable after clearList");

    destroyList(head);
    check(head == nullptr, "destroyList nulls the caller's pointer");
    destroyList(head);
    check(head == nullptr, "destroyList tolerates a null pointer");

    LinkList fresh = createList();
    insertTail(fresh, items[0]);
    check(listLength(fresh) == 1, "a new list works after a destroy");
    destroyList(fresh);

    if (failed == 0) std::cout << "All list deletion tests passed.\n";
    return failed == 0 ? 0 : 1;
}

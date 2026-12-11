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
    Node* hits[4] = {};
    check(findById(head, 1) == nullptr, "id lookup handles an empty list");
    check(findPrevById(head, 1) == nullptr, "predecessor lookup handles an empty list");
    check(findByName(head, "奶茶") == nullptr, "name lookup handles an empty list");
    check(findByNameLike(head, "奶茶", hits, 4) == 0,
          "fuzzy lookup handles an empty list");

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

    check(findById(head, 1) == nodes[0], "id lookup finds the first node");
    check(findById(head, 3) == nodes[2], "id lookup finds a middle node");
    check(findById(head, 4) == nodes[3], "id lookup finds the last node");
    check(findById(head, 99) == nullptr, "id lookup reports a missing id");

    check(findPrevById(head, 1) == head, "the first node's predecessor is head");
    check(findPrevById(head, 3) == nodes[1], "predecessor lookup finds a middle predecessor");
    check(findPrevById(head, 4) == nodes[2], "predecessor lookup finds the last predecessor");
    check(findPrevById(head, 99) == nullptr, "predecessor lookup reports a missing id");

    check(findByName(head, "柠檬水") == nodes[1], "exact-name lookup finds the node");
    check(findByName(head, "柠檬") == nullptr, "exact-name lookup does not accept a substring");
    check(findByName(head, "红茶") == nullptr, "exact-name lookup reports a missing name");

    check(findByNameLike(head, "奶茶", hits, 4) == 2, "fuzzy lookup counts all matches");
    check(hits[0] == nodes[0] && hits[1] == nodes[2],
          "fuzzy lookup preserves list order");
    check(findByNameLike(head, "珍珠", hits, 4) == 2, "fuzzy lookup matches another keyword");
    check(hits[0] == nodes[0] && hits[1] == nodes[3],
          "fuzzy lookup collects the correct nodes");
    check(findByNameLike(head, "红茶", hits, 4) == 0, "fuzzy lookup reports no matches");

    Node* one[1] = {};
    check(findByNameLike(head, "珍珠", one, 1) == 2,
          "the returned count is not limited by capacity");
    check(one[0] == nodes[0], "a small result array stores only up to its capacity");
    check(findByNameLike(head, "奶茶", nullptr, 0) == 2,
          "zero-capacity counting does not write through the result pointer");

    destroyList(head);
    if (failed == 0) std::cout << "All list lookup tests passed.\n";
    return failed == 0 ? 0 : 1;
}

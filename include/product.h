#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

// 商品信息，对应数据文件中的一行
struct Product {
    int id;             // 编号，唯一且大于 0
    std::string name;   // 名称，非空、无空格、不超过 20 个字符
    double price;       // 单价，不小于 0
    int stock;          // 库存，不小于 0
};

// 单链表结点
struct Node {
    Product data;
    Node* next;
};

// 带头结点的单链表，头结点不存商品
typedef Node* LinkList;

// 排序比较函数：a 应排在 b 前面时返回 true
typedef bool (*Compare)(const Product& a, const Product& b);

// ---- 链表核心 list_core.cpp ----
LinkList createList();
Node* createNode(const Product& p);
void insertTail(LinkList head, const Product& p);
int listLength(LinkList head);
bool isEmpty(LinkList head);
Node* findById(LinkList head, int id);
Node* findPrevById(LinkList head, int id);
Node* findByName(LinkList head, const std::string& name);
int findByNameLike(LinkList head, const std::string& key, Node** results, int cap);
void deleteById(LinkList head, int id);
void clearList(LinkList head);
void destroyList(LinkList& head);

// ---- 输出呈现 display.cpp ----
void clearScreen();
void showTip(bool ok, const std::string& msg);
void printHeader();
void printProduct(const Product& p);
void printList(LinkList head);

// ---- 文件读写 file_io.cpp ----
std::string formatPrice(double price);
bool fileExists(const std::string& path);
bool parseLine(const std::string& line, Product& p);
int loadFromFile(LinkList head, const std::string& path);
bool saveToFile(LinkList head, const std::string& path);
bool backupFile(const std::string& path);
bool reloadFromFile(LinkList head, const std::string& path);

// ---- 键盘输入 input_util.cpp ----
bool isInputClosed();
bool readLine(std::string& line);
bool readInt(const std::string& prompt, int min, int max, int& value);
bool readDouble(const std::string& prompt, double min, double max, double& value);
bool readName(const std::string& prompt, std::string& name);
bool askYesNo(const std::string& prompt);
void pauseScreen();

// ---- 业务操作 crud.cpp ----
void queryById(LinkList head);
void queryByName(LinkList head);
void queryByStockRange(LinkList head);
void queryAll(LinkList head);
void menuQuery(LinkList head);
void addProduct(LinkList head, bool& dirty);
void deleteProduct(LinkList head, bool& dirty);
void updateProduct(LinkList head, bool& dirty);

// ---- 排序统计 sort_stat.cpp ----
bool cmpById(const Product& a, const Product& b);
bool cmpByName(const Product& a, const Product& b);
bool cmpByPrice(const Product& a, const Product& b);
bool cmpByStock(const Product& a, const Product& b);
void sortList(LinkList head, Compare cmp, bool ascending);
void menuSort(LinkList head, bool& dirty);
void menuStat(LinkList head);
void lowStockAlert(LinkList head);

// ---- 主控 main.cpp ----
void showMainMenu();
void runSystem(LinkList head, const std::string& path);

#endif

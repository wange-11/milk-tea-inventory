// ============================================================
// crud.cpp —— 模块四：业务操作（负责人：年国航）
// 职责：查询、增加、删除、修改四类交互业务。
// 依赖：链表核心（查找/判空/计数）、输出呈现（表格与提示）、
//       键盘输入（readInt 等，接口已在 product.h 冻结）。
// 进度：按方案阶段化实现——12/11 先交付 queryById、queryAll；
//       queryByName/queryByStockRange/menuQuery 于 12/13 补齐，
//       addProduct/deleteProduct/updateProduct 于 12/14-12/15 补齐。
// ============================================================

#include "../include/product.h"

#include <climits>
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

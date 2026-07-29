#include "linkedlist.h"
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

int passCount = 0;
int failCount = 0;

// 辅助宏：检查条件，打印 PASS/FAIL
#define CHECK(cond, msg) do { \
    if (cond) { cout << "  [PASS] " << msg << endl; passCount++; } \
    else      { cout << "  [FAIL] " << msg << " (期望: " #cond ")" << endl; failCount++; } \
} while(0)

// 辅助宏：期望抛出 out_of_range 异常
#define EXPECT_THROW(expr, msg) do { \
    bool thrown = false; \
    try { expr; } \
    catch (const std::out_of_range&) { thrown = true; } \
    if (thrown) { cout << "  [PASS] " << msg << endl; passCount++; } \
    else        { cout << "  [FAIL] " << msg << " (期望抛出异常但未抛出)" << endl; failCount++; } \
} while(0)

// 辅助函数：打印链表内容
void printList(const linkedlist& list, const string& label) {
    cout << "  " << label << ": size=" << list.getsize() << " [";
    for (int i = 0; i < list.getsize(); i++) {
        if (i > 0) cout << " -> ";
        cout << list.value_at(i);
    }
    cout << "]" << endl;
}

int main() {
    cout << "====================================\n";
    cout << "      linkedlist 测试程序\n";
    cout << "====================================\n\n";

    // ===== 1. 构造函数与空链表 =====
    cout << "--- 1. 构造函数与空链表 ---" << endl;
    {
        linkedlist list;
        CHECK(list.getsize() == 0, "空链表 getsize() == 0");
        CHECK(list.empty() == true, "空链表 empty() == true");
        EXPECT_THROW(list.value_at(0), "空链表 value_at(0) 应抛异常");
        EXPECT_THROW(list.pop_front(), "空链表 pop_front() 应抛异常");
        EXPECT_THROW(list.pop_back(), "空链表 pop_back() 应抛异常");
        EXPECT_THROW(list.front(), "空链表 front() 应抛异常");
        EXPECT_THROW(list.back(), "空链表 back() 应抛异常");
    }
    cout << endl;

    // ===== 2. push_back & 基本访问 =====
    cout << "--- 2. push_back & 基本访问 ---" << endl;
    {
        linkedlist list;
        list.push_back(10);
        CHECK(list.getsize() == 1, "push_back(10) 后 size == 1");
        CHECK(list.front() == 10, "front() == 10");
        CHECK(list.back() == 10, "back() == 10 (单元素时 front==back)");
        CHECK(list.value_at(0) == 10, "value_at(0) == 10");

        list.push_back(20);
        list.push_back(30);
        CHECK(list.getsize() == 3, "再 push 两个后 size == 3");
        CHECK(list.value_at(0) == 10, "value_at(0) == 10");
        CHECK(list.value_at(1) == 20, "value_at(1) == 20");
        CHECK(list.value_at(2) == 30, "value_at(2) == 30");
        CHECK(list.front() == 10, "front() == 10");
        CHECK(list.back() == 30, "back() == 30");
        printList(list, "当前链表");
    }
    cout << endl;

    // ===== 3. push_front =====
    cout << "--- 3. push_front ---" << endl;
    {
        linkedlist list;
        list.push_front(10);   // [10]
        list.push_front(20);   // [20, 10]
        list.push_front(30);   // [30, 20, 10]
        CHECK(list.getsize() == 3, "push_front 3 次后 size == 3");
        CHECK(list.value_at(0) == 30, "value_at(0) == 30 (新头)");
        CHECK(list.value_at(1) == 20, "value_at(1) == 20");
        CHECK(list.value_at(2) == 10, "value_at(2) == 10");
        CHECK(list.front() == 30, "front() == 30");
        CHECK(list.back() == 10, "back() == 10");
        printList(list, "当前链表");
    }
    cout << endl;

    // ===== 4. pop_front =====
    cout << "--- 4. pop_front ---" << endl;
    {
        linkedlist list;
        list.push_back(10);
        list.push_back(20);
        list.push_back(30);   // [10, 20, 30]

        int val = list.pop_front();
        CHECK(val == 10, "pop_front() 返回 10");
        CHECK(list.getsize() == 2, "pop 后 size == 2");
        CHECK(list.front() == 20, "front() == 20 (新头)");
        printList(list, "pop_front 后");

        val = list.pop_front();
        CHECK(val == 20, "pop_front() 返回 20");

        val = list.pop_front();
        CHECK(val == 30, "pop_front() 返回 30");
        CHECK(list.empty() == true, "全部 pop 后 empty() == true");
    }
    cout << endl;

    // ===== 5. pop_back =====
    cout << "--- 5. pop_back ---" << endl;
    {
        linkedlist list;
        list.push_back(10);
        list.push_back(20);
        list.push_back(30);   // [10, 20, 30]

        int val = list.pop_back();
        CHECK(val == 30, "pop_back() 返回 30");
        CHECK(list.getsize() == 2, "pop 后 size == 2");
        CHECK(list.back() == 20, "back() == 20 (新尾)");
        printList(list, "pop_back 后");

        // pop 到只剩一个
        val = list.pop_back();
        CHECK(val == 20, "pop_back() 返回 20");
        CHECK(list.getsize() == 1, "size == 1");

        // pop 最后一个 (size==1 特判路径)
        val = list.pop_back();
        CHECK(val == 10, "pop_back() 返回 10 (最后一个)");
        CHECK(list.empty() == true, "全部 pop 后 empty() == true");
        CHECK(list.getsize() == 0, "size == 0");
    }
    cout << endl;

    // ===== 6. pop_back 后再 push_back（状态一致性验证）=====
    cout << "--- 6. pop_back 后再 push_back（状态一致性）---" << endl;
    {
        linkedlist list;
        list.push_back(10);
        list.push_back(20);
        list.push_back(30);   // [10, 20, 30]

        list.pop_back();      // 删掉 30 -> [10, 20]
        list.push_back(99);   // 接在 20 后面 -> [10, 20, 99]

        CHECK(list.getsize() == 3, "size == 3");
        CHECK(list.back() == 99, "back() == 99");
        CHECK(list.value_at(0) == 10, "value_at(0) == 10");
        CHECK(list.value_at(1) == 20, "value_at(1) == 20");
        CHECK(list.value_at(2) == 99, "value_at(2) == 99");
        printList(list, "pop_back + push_back 后");
    }
    cout << endl;

    // ===== 7. insert =====
    cout << "--- 7. insert ---" << endl;
    {
        linkedlist list;

        // 空链表 insert(0)
        list.insert(0, 50);
        CHECK(list.getsize() == 1, "空表 insert(0,50) 后 size == 1");
        CHECK(list.value_at(0) == 50, "value_at(0) == 50");
        printList(list, "空表 insert(0,50)");

        list.push_back(60);
        list.push_back(70);   // [50, 60, 70]

        // insert 到头部 (index==0)
        list.insert(0, 40);
        CHECK(list.value_at(0) == 40, "insert(0,40) 后 value_at(0) == 40");
        CHECK(list.getsize() == 4, "size == 4");
        printList(list, "insert(0,40) 后");

        // insert 到中间 (index==2)
        list.insert(2, 55);   // 新节点成为 position 2
        CHECK(list.value_at(2) == 55, "insert(2,55) 后 value_at(2) == 55");
        CHECK(list.getsize() == 5, "size == 5");
        printList(list, "insert(2,55) 后");

        // insert 到末尾 (index == size)
        list.insert(5, 80);
        CHECK(list.value_at(5) == 80, "insert(5,80) 后 value_at(5) == 80");
        CHECK(list.back() == 80, "back() == 80");
        CHECK(list.getsize() == 6, "size == 6");
        printList(list, "insert(5,80) 后");

        // insert 越界
        EXPECT_THROW(list.insert(-1, 0), "insert(-1) 应抛异常");
        EXPECT_THROW(list.insert(100, 0), "insert(100) 应抛异常");
    }
    cout << endl;

    // ===== 8. erase =====
    cout << "--- 8. erase ---" << endl;
    {
        linkedlist list;
        list.push_back(10);
        list.push_back(20);
        list.push_back(30);
        list.push_back(40);
        list.push_back(50);   // [10, 20, 30, 40, 50]

        // erase 中间
        list.erase(2);        // 删 30
        CHECK(list.getsize() == 4, "erase(2) 后 size == 4");
        CHECK(list.value_at(2) == 40, "value_at(2) == 40 (原 40 上移)");
        printList(list, "erase(2) 后");

        // erase 头部
        list.erase(0);        // 删 10
        CHECK(list.value_at(0) == 20, "erase(0) 后 value_at(0) == 20");
        CHECK(list.getsize() == 3, "size == 3");
        printList(list, "erase(0) 后");

        // erase 尾部
        list.erase(2);        // 删 50 (最后一个)
        CHECK(list.getsize() == 2, "size == 2");
        CHECK(list.back() == 40, "back() == 40");
        printList(list, "erase(2) 后 (删尾)");

        // erase 越界
        EXPECT_THROW(list.erase(-1), "erase(-1) 应抛异常");
        EXPECT_THROW(list.erase(100), "erase(100) 应抛异常");

        // erase 到空
        list.erase(0);
        list.erase(0);
        CHECK(list.empty() == true, "全部 erase 后 empty() == true");

        // erase 空链表
        EXPECT_THROW(list.erase(0), "空链表 erase(0) 应抛异常");
    }
    cout << endl;

    // ===== 9. remove_value =====
    cout << "--- 9. remove_value ---" << endl;
    {
        linkedlist list;
        list.push_back(10);
        list.push_back(20);
        list.push_back(30);
        list.push_back(20);   // [10, 20, 30, 20]

        // 删中间的值（删第一个匹配的 20）
        bool found = list.remove_value(20);
        CHECK(found == true, "remove_value(20) 返回 true");
        CHECK(list.getsize() == 3, "size == 3");
        CHECK(list.value_at(0) == 10, "value_at(0) == 10");
        CHECK(list.value_at(1) == 30, "value_at(1) == 30 (第一个 20 被删)");
        CHECK(list.value_at(2) == 20, "value_at(2) == 20 (第二个 20 保留)");
        printList(list, "remove_value(20) 后");

        // 删头部的值
        found = list.remove_value(10);
        CHECK(found == true, "remove_value(10) 返回 true");
        CHECK(list.value_at(0) == 30, "value_at(0) == 30");
        printList(list, "remove_value(10) 后");

        // 删尾部的值
        found = list.remove_value(20);
        CHECK(found == true, "remove_value(20) 返回 true (删尾)");
        CHECK(list.getsize() == 1, "size == 1");
        CHECK(list.value_at(0) == 30, "value_at(0) == 30");
        printList(list, "remove_value(20) 后 (删尾)");

        // 删不存在的值
        found = list.remove_value(999);
        CHECK(found == false, "remove_value(999) 返回 false");
        CHECK(list.getsize() == 1, "size 仍为 1");

        // 空链表 remove_value
        list.erase(0);
        CHECK(list.remove_value(10) == false, "空链表 remove_value 返回 false");
    }
    cout << endl;

    // ===== 10. value_at 边界 =====
    cout << "--- 10. value_at 边界 ---" << endl;
    {
        linkedlist list;
        list.push_back(10);
        list.push_back(20);   // [10, 20]

        CHECK(list.value_at(0) == 10, "value_at(0) == 10");
        CHECK(list.value_at(1) == 20, "value_at(1) == 20");
        EXPECT_THROW(list.value_at(-1), "value_at(-1) 应抛异常");
        EXPECT_THROW(list.value_at(2), "value_at(2) 应抛异常 (越界)");
    }
    cout << endl;

    // ===== 11. 拷贝构造函数 =====
    cout << "--- 11. 拷贝构造函数 ---" << endl;
    {
        linkedlist original;
        original.push_back(10);
        original.push_back(20);
        original.push_back(30);   // [10, 20, 30]

        linkedlist copy(original);   // 拷贝构造
        CHECK(copy.getsize() == 3, "拷贝后 size == 3");
        CHECK(copy.value_at(0) == 10, "拷贝 value_at(0) == 10");
        CHECK(copy.value_at(1) == 20, "拷贝 value_at(1) == 20");
        CHECK(copy.value_at(2) == 30, "拷贝 value_at(2) == 30");

        // 修改 original，copy 不应受影响（深拷贝验证）
        original.push_back(40);
        CHECK(original.getsize() == 4, "original push_back 后 size == 4");
        CHECK(copy.getsize() == 3, "copy size 仍为 3 (深拷贝独立)");

        // 修改 copy，original 不应受影响
        copy.push_back(99);
        CHECK(copy.getsize() == 4, "copy push_back 后 size == 4");
        CHECK(copy.value_at(3) == 99, "copy value_at(3) == 99");
        CHECK(original.value_at(3) == 40, "original value_at(3) == 40 (不受影响)");

        printList(original, "original");
        printList(copy, "copy");

        // 拷贝空链表
        linkedlist emptyList;
        linkedlist emptyCopy(emptyList);
        CHECK(emptyCopy.empty() == true, "拷贝空链表后 empty() == true");
    }
    cout << endl;

    // ===== 12. operator= =====
    cout << "--- 12. operator= ---" << endl;
    {
        linkedlist list1;
        list1.push_back(1);
        list1.push_back(2);    // [1, 2]

        linkedlist list2;
        list2.push_back(100);
        list2.push_back(200);
        list2.push_back(300);  // [100, 200, 300]

        // 正常赋值
        list1 = list2;
        CHECK(list1.getsize() == 3, "赋值后 list1 size == 3");
        CHECK(list1.value_at(0) == 100, "list1 value_at(0) == 100");
        CHECK(list1.value_at(1) == 200, "list1 value_at(1) == 200");
        CHECK(list1.value_at(2) == 300, "list1 value_at(2) == 300");

        // list2 不应变
        CHECK(list2.getsize() == 3, "list2 size 仍为 3");

        // 修改 list2，list1 不应变（深拷贝验证）
        list2.push_back(400);
        CHECK(list2.getsize() == 4, "list2 push_back 后 size == 4");
        CHECK(list1.getsize() == 3, "list1 size 仍为 3 (独立)");

        printList(list1, "list1 (赋值后)");
        printList(list2, "list2 (修改后)");

        // 自赋值
        linkedlist list3;
        list3.push_back(10);
        list3.push_back(20);
        list3 = list3;         // 自赋值
        CHECK(list3.getsize() == 2, "自赋值后 size == 2");
        CHECK(list3.value_at(0) == 10, "自赋值后 value_at(0) == 10");
        CHECK(list3.value_at(1) == 20, "自赋值后 value_at(1) == 20");
        printList(list3, "list3 (自赋值后)");

        // 赋值空链表
        linkedlist emptyList;
        list3 = emptyList;
        CHECK(list3.empty() == true, "赋值空链表后 empty() == true");
        CHECK(list3.getsize() == 0, "size == 0");

        // 链式赋值 a = b = c
        linkedlist a, b, c;
        c.push_back(1);
        c.push_back(2);
        a = b = c;
        CHECK(a.getsize() == 2, "链式赋值 a size == 2");
        CHECK(b.getsize() == 2, "链式赋值 b size == 2");
        CHECK(a.value_at(0) == 1, "a value_at(0) == 1");
        CHECK(b.value_at(1) == 2, "b value_at(1) == 2");
    }
    cout << endl;

    // ===== 13. 综合操作序列 =====
    cout << "--- 13. 综合操作序列 ---" << endl;
    {
        linkedlist list;
        list.push_back(1);
        list.push_front(0);
        list.push_back(2);
        list.push_back(3);
        // [0, 1, 2, 3]
        printList(list, "初始");

        list.insert(2, 99);
        // [0, 1, 99, 2, 3]
        printList(list, "insert(2,99)");
        CHECK(list.value_at(2) == 99, "value_at(2) == 99");

        list.remove_value(99);
        // [0, 1, 2, 3]
        printList(list, "remove_value(99)");
        CHECK(list.getsize() == 4, "size == 4");

        list.erase(0);
        list.erase(0);
        // [2, 3]
        printList(list, "erase(0) x2");
        CHECK(list.front() == 2, "front() == 2");
        CHECK(list.back() == 3, "back() == 3");

        list.pop_front();
        list.pop_back();
        CHECK(list.empty() == true, "清空后 empty() == true");
    }
    cout << endl;

    // ===== 14. 析构函数（隐式测试：作用域结束时自动释放）=====
    cout << "--- 14. 析构函数 (作用域结束自动释放) ---" << endl;
    {
        linkedlist list;
        for (int i = 0; i < 100; i++) {
            list.push_back(i);
        }
        CHECK(list.getsize() == 100, "push 100 个元素后 size == 100");
        // 作用域结束时自动调用析构，CRT 可检测是否有泄漏
        cout << "  [INFO] 作用域结束，析构函数将自动释放 100 个节点" << endl;
    }
    cout << endl;

    // ===== 汇总 =====
    cout << "====================================\n";
    cout << "         测试汇总\n";
    cout << "====================================\n";
    cout << "  通过: " << passCount << endl;
    cout << "  失败: " << failCount << endl;
    if (failCount == 0) {
        cout << "\n  全部通过！\n" << endl;
    }
    else {
        cout << "\n  有 " << failCount << " 个测试失败，请检查上方 [FAIL] 项\n" << endl;
    }

    return 0;
}
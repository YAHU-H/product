#include "Order.h"
#include <ctime>
#include <cstring>
#include <sstream>
#include <vector>
using namespace std;

// 获取当前时间字符串（格式：Wed Jul  1 16:00:00 2026）
string getCurrentTimeStr() {
    time_t now = time(nullptr);
    struct tm t; localtime_s(&t, &now);
    char buf[64];
    asctime_s(buf, sizeof(buf), &t);
    // 去掉末尾换行符
    size_t len = strlen(buf);
    if (len > 0 && buf[len-1] == '\n') buf[len-1] = 0;
    return string(buf);
}

// 构造函数：初始化订单基本信息，状态默认为待付款
Order::Order(int oid, int cid, double total)
    : orderId(oid), customerId(cid), totalAmount(total), status(OrderStatus::PENDING) {
    createTime = getCurrentTimeStr();
    updateTime = createTime;
}

// 添加订单项
void Order::addItem(int pid, const string& name, double price, int qty, double sub) {
    items.push_back({pid, name, price, qty, sub});
}

// 显示订单详情
void Order::display() const {
    cout << "订单#" << orderId << "  顾客ID:" << customerId
         << "  状态:";
    switch(status) {
        case OrderStatus::PENDING:   cout << "待付款"; break;
        case OrderStatus::PAID:      cout << "已付款"; break;
        case OrderStatus::SHIPPED:   cout << "已发货"; break;
        case OrderStatus::COMPLETED: cout << "已完成"; break;
        case OrderStatus::CANCELLED: cout << "已取消"; break;
    }
    cout << "  总额:￥" << totalAmount << "\n  创建:" << createTime
         << "\n  更新:" << updateTime << "\n";
    for (size_t i = 0; i < items.size(); ++i) {
        cout << "    " << i+1 << ". " << items[i].productName
             << " x" << items[i].quantity
             << " = ￥" << items[i].subtotal << "\n";
    }
}

// 更新订单状态（同时更新时间）
void Order::updateStatus(OrderStatus s) {
    status = s;
    updateTime = getCurrentTimeStr();
}

// 序列化订单（不含订单项，简化）
string Order::serialize() const {
    string s = to_string(orderId) + "|"
               + to_string(customerId) + "|"
               + to_string(totalAmount) + "|"
               + to_string((int)status) + "|"
               + createTime + "|"
               + updateTime;
    return s;
}

// 反序列化订单
Order* Order::deserialize(const string& data) {
    vector<string> parts;
    size_t start = 0, pos = data.find('|');
    while (pos != string::npos) {
        parts.push_back(data.substr(start, pos - start));
        start = pos + 1; pos = data.find('|', start);
    }
    parts.push_back(data.substr(start));
    if (parts.size() >= 6) {
        int oid = stoi(parts[0]), cid = stoi(parts[1]);
        double total = stod(parts[2]);
        int st = stoi(parts[3]);
        Order* o = new Order(oid, cid, total);
        o->status = (OrderStatus)st;
        o->createTime = parts[4];
        o->updateTime = parts[5];
        return o;
    }
    return nullptr;
}

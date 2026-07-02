#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 订单状态枚举
enum class OrderStatus { PENDING, PAID, SHIPPED, COMPLETED, CANCELLED };

// 订单项结构体
struct OrderItem {
    int productId;       // 商品ID
    string productName;  // 商品名称
    double unitPrice;    // 单价
    int quantity;        // 数量
    double subtotal;     // 小计
};

// 订单类
class Order {
private:
    int orderId;          // 订单ID
    int customerId;       // 顾客ID
    vector<OrderItem> items; // 订单项列表
    double totalAmount;   // 总金额
    OrderStatus status;   // 订单状态
    string createTime;    // 创建时间
    string updateTime;    // 更新时间

public:
    Order(int oid, int cid, double total);
    void addItem(int pid, const string& name, double price, int qty, double subtotal); // 添加订单项
    void display() const;               // 显示订单信息
    void updateStatus(OrderStatus s);   // 更新订单状态

    // Getter
    int getOrderId() const { return orderId; }
    int getCustomerId() const { return customerId; }
    double getTotalAmount() const { return totalAmount; }
    OrderStatus getStatus() const { return status; }
    const vector<OrderItem>& getItems() const { return items; }

    string serialize() const;              // 序列化
    static Order* deserialize(const string& data); // 反序列化
};

#endif

#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include <string>
#include <vector>
#include "Product.h"
#include "User.h"
#include "Order.h"
using namespace std;

// 库存管理类（核心类，管理所有商品、用户、订单）
class Inventory {
private:
    vector<Product*> products;       // 商品列表
    vector<User*> users;             // 用户列表
    vector<Order*> orders;           // 订单列表
    int nextProductId, nextUserId, nextOrderId;  // 下一个ID（自增）
    static const string PRODUCT_FILE, USER_FILE, ORDER_FILE; // 数据文件名

public:
    Inventory();
    ~Inventory();

    // ===== 商品管理 =====
    void addProduct(Product* p);
    bool removeProduct(int id);
    Product* findProductById(int id) const;
    void displayAllProducts() const;
    void searchProducts(const string& kw) const;
    vector<Product*> getLowStockProducts() const;
    int getProductCount() const { return (int)products.size(); }

    // ===== 用户管理 =====
    void addUser(User* u);
    User* login(const string& username, const string& password) const;
    bool registerCustomer(const string& username, const string& password, const string& realName);
    int getNextUserId() { return nextUserId++; }

    // ===== 订单管理 =====
    void addOrder(Order* o);
    Order* findOrderById(int id) const;
    void displayAllOrders() const;
    void displaySalesReport() const;

    int getNextProductId() { return nextProductId++; }
    int getNextOrderId() { return nextOrderId++; }

    // ===== 数据持久化 =====
    void saveAllData();    // 保存所有数据到文件
    void loadAllData();    // 从文件加载所有数据
    void initSampleData(); // 初始化示例数据

private:
    // 私有持久化方法
    void saveProducts();
    void saveUsers();
    void saveOrders();
    void loadProducts();
    void loadUsers();
    void loadOrders();
};

#endif

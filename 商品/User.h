#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include <vector>
#include "Product.h"
#include "Order.h"
using namespace std;

// 用户角色枚举
enum class UserRole { ADMIN, CUSTOMER };

// 购物车项结构体
struct CartItem {
    int productId;   // 商品ID
    int quantity;    // 数量
};

class Inventory;  // 前向声明（避免循环依赖）

// 用户基类（抽象类）
class User {
protected:
    int id;
    string username, password, realName;
    UserRole role;
public:
    User(int id, const string& u, const string& p,
         const string& n, UserRole r);
    virtual ~User();

    // 纯虚函数（子类必须实现）
    virtual void displayMenu() const = 0;       // 显示菜单
    virtual bool handleChoice(int c, Inventory& inv) = 0;  // 处理菜单选择
    virtual string getRoleString() const = 0;   // 获取角色名

    // Getter
    int getId() const { return id; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    string getRealName() const { return realName; }
    UserRole getRole() const { return role; }
    bool verifyPassword(const string& pwd) const { return password == pwd; }
    void setPassword(const string& p) { password = p; }  // 新增：修改密码

    // 序列化
    virtual string serialize() const;
    static User* deserialize(const string& data, UserRole role);
};

// 管理员类
class Admin : public User {
public:
    Admin(int id, const string& u, const string& p, const string& n);
    void displayMenu() const override;
    bool handleChoice(int c, Inventory& inv) override;
    string getRoleString() const override { return "管理员"; }

private:
    void addProduct(Inventory& inv);       // 添加商品
    void deleteProduct(Inventory& inv);    // 删除商品
    void modifyProduct(Inventory& inv);    // 修改商品
    void viewAllProducts(Inventory& inv);  // 查看所有商品
    void viewLowStockAlerts(Inventory& inv); // 低库存预警
    void viewAllOrders(Inventory& inv);    // 查看所有订单
    void updateOrderStatus(Inventory& inv); // 更新订单状态
    void viewSalesReport(Inventory& inv);  // 查看销售报表
};

// 顾客类
class Customer : public User {
private:
    vector<CartItem> cart;      // 购物车
    vector<int> myOrderIds;     // 我的订单ID列表
public:
    Customer(int id, const string& u, const string& p, const string& n);
    void displayMenu() const override;
    bool handleChoice(int c, Inventory& inv) override;
    string getRoleString() const override { return "顾客"; }

    void addToCart(Inventory& inv);       // 加入购物车
    void viewCart(Inventory& inv) const;  // 查看购物车
    void removeFromCart(Inventory& inv);  // 移除购物车项
    void clearCart() { cart.clear(); }    // 清空购物车

    void checkout(Inventory& inv);        // 结算下单
    void viewMyOrders(Inventory& inv) const; // 查看我的订单

    void addOrderId(int oid) { myOrderIds.push_back(oid); }

    string serialize() const override;    // 序列化（覆盖父类）
};

#endif

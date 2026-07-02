#include "Inventory.h"
#include <fstream>
#include <algorithm>
#include <sstream>
#include <vector>
using namespace std;

// 数据文件名（静态成员定义，使用绝对路径）
const string Inventory::PRODUCT_FILE = "E:/编程/ProductInventorySystem/products.txt";
const string Inventory::USER_FILE = "E:/编程/ProductInventorySystem/users.txt";
const string Inventory::ORDER_FILE = "E:/编程/ProductInventorySystem/orders.txt";

// 构造函数：初始化ID计数器
Inventory::Inventory() : nextProductId(1), nextUserId(1), nextOrderId(1) {}
// 析构函数：释放所有动态分配的对象
Inventory::~Inventory() {
    for (auto p : products) delete p;
    for (auto u : users) delete u;
    for (auto o : orders) delete o;
}

void Inventory::addProduct(Product* p) { products.push_back(p); }
void Inventory::addUser(User* u) { users.push_back(u); }
void Inventory::addOrder(Order* o) { orders.push_back(o); }

// 删除商品（按ID查找）
bool Inventory::removeProduct(int id) {
    for (auto it = products.begin(); it != products.end(); ++it)
        if ((*it)->getId() == id) { delete *it; products.erase(it); return true; }
    return false;
}

// 按ID查找商品
Product* Inventory::findProductById(int id) const {
    for (auto p : products) if (p->getId() == id) return p;
    return nullptr;
}

// 显示所有商品
void Inventory::displayAllProducts() const {
    cout << "\n========== 商品列表 ==========\n";
    if (products.empty()) { cout << "暂无商品!\n"; return; }
    for (auto p : products) p->display();
    cout << "共 " << products.size() << " 件商品\n";
}

// 搜索商品（匹配名称或描述）
void Inventory::searchProducts(const string& kw) const {
    cout << "\n========== 搜索结果 ==========\n";
    bool found = false;
    for (auto p : products) {
        string name = p->getName();
        string desc = p->getDescription();
        if (name.find(kw) != string::npos || desc.find(kw) != string::npos) {
            p->display(); found = true;
        }
    }
    if (!found) cout << "未找到匹配商品!\n";
}

// 获取低库存商品列表（库存<10）
vector<Product*> Inventory::getLowStockProducts() const {
    vector<Product*> result;
    for (auto p : products)
        if (p->getStock() < 10) result.push_back(p);
    return result;
}

// 用户登录验证
User* Inventory::login(const string& username, const string& password) const {
    for (auto u : users)
        if (u->getUsername() == username && u->verifyPassword(password)) return u;
    return nullptr;
}

// 注册新顾客（检查用户名是否重复）
bool Inventory::registerCustomer(const string& username, const string& password, const string& realName) {
    for (auto u : users) if (u->getUsername() == username) return false;
    Customer* c = new Customer(nextUserId++, username, password, realName);
    users.push_back(c);
    return true;
}

// 按ID查找订单
Order* Inventory::findOrderById(int id) const {
    for (auto o : orders) if (o->getOrderId() == id) return o;
    return nullptr;
}

// 显示所有订单
void Inventory::displayAllOrders() const {
    cout << "\n========== 所有订单 ==========\n";
    if (orders.empty()) { cout << "暂无订单!\n"; return; }
    for (auto o : orders) o->display();
}

// 显示销售报表
void Inventory::displaySalesReport() const {
    cout << "\n========== 销售报表 ==========\n";
    if (orders.empty()) { cout << "暂无数据!\n"; return; }
    int pending = 0, paid = 0, shipped = 0, completed = 0;
    double totalSales = 0;
    for (auto o : orders) {
        switch (o->getStatus()) {
            case OrderStatus::PENDING:   pending++; break;
            case OrderStatus::PAID:      paid++; break;
            case OrderStatus::SHIPPED:   shipped++; break;
            case OrderStatus::COMPLETED: completed++; totalSales += o->getTotalAmount(); break;
        }
    }
    cout << "订单总数: " << orders.size()
         << "  待付款:" << pending << "  已付款:" << paid
         << "  已发货:" << shipped << "  已完成:" << completed << "\n";
    cout << "总销售额(已完成): ￥" << totalSales << "\n";
}

// ============ 数据持久化 ============

// 保存所有数据
void Inventory::saveAllData() {
    saveProducts(); saveUsers(); saveOrders();
    cout << "数据已保存!\n";
}

// 加载所有数据
void Inventory::loadAllData() {
    loadProducts(); loadUsers(); loadOrders();
    cout << "数据已加载!\n";
}

// 保存商品到文件
void Inventory::saveProducts() {
    ofstream f(PRODUCT_FILE);
    if (!f.is_open()) return;
    for (auto p : products) {
        f << p->getId() << "|" << p->getName() << "|" << p->getPrice() << "|" << p->getStock() << "|"
          << p->getDescription() << "|" << (int)p->getType() << "|";
        // 根据类型写入特有信息
        Book* b = dynamic_cast<Book*>(p);
        Electronics* e = dynamic_cast<Electronics*>(p);
        Clothing* c = dynamic_cast<Clothing*>(p);
        if (b) f << b->getAuthor() << "|" << b->getPages();
        else if (e) f << e->getBrand() << "|" << e->getWarrantyMonths();
        else if (c) f << c->getSize() << "|" << c->getMaterial();
        f << "|" << p->getDiscountRate() << "|" << (int)p->getDiscountType() << "\n";
    }
}

// 从文件加载商品
void Inventory::loadProducts() {
    ifstream f(PRODUCT_FILE);
    if (!f.is_open()) return;
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        // 解析：id|name|price|stock|desc|type|detail1|detail2|discountRate|discountType
        vector<string> parts;
        size_t start = 0, pos = line.find('|');
        while (pos != string::npos) {
            parts.push_back(line.substr(start, pos - start));
            start = pos + 1; pos = line.find('|', start);
        }
        parts.push_back(line.substr(start));
        if (parts.size() >= 10) {
            int id = atoi(parts[0].c_str());
            double price = atof(parts[2].c_str());
            int stock = atoi(parts[3].c_str());
            int type = atoi(parts[5].c_str());
            double dr = atof(parts[8].c_str());
            int dt = atoi(parts[9].c_str());
            Product* p = nullptr;
            if (type == 0) { // 图书
                p = new Book(id, parts[1], price, stock, parts[4], parts[6], atoi(parts[7].c_str()));
            } else if (type == 1) { // 电子产品
                p = new Electronics(id, parts[1], price, stock, parts[4], parts[6], atoi(parts[7].c_str()));
            } else { // 服装
                p = new Clothing(id, parts[1], price, stock, parts[4], parts[6], parts[7]);
            }
            if (p) {
                p->setDiscountRate(dr);
                p->setDiscountType((DiscountType)dt);
                products.push_back(p);
                if (id >= nextProductId) nextProductId = id + 1;
            }
        }
    }
}

// 保存用户到文件
void Inventory::saveUsers() {
    ofstream f(USER_FILE);
    if (!f.is_open()) return;
    for (auto u : users) {
        int role = (u->getRole() == UserRole::ADMIN) ? 0 : 1;
        f << role << "|" << u->getUsername() << "|" << u->getPassword() << "|" << u->getRealName() << "\n";
    }
}

// 从文件加载用户
void Inventory::loadUsers() {
    ifstream f(USER_FILE);
    if (!f.is_open()) return;
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        // 格式：role|username|password|realName
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1+1);
        size_t p3 = line.find('|', p2+1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;
        int role = atoi(line.substr(0, p1).c_str());
        string username = line.substr(p1+1, p2-p1-1);
        string password = line.substr(p2+1, p3-p2-1);
        string realName = line.substr(p3+1);
        User* u = nullptr;
        if (role == 0) u = new Admin(nextUserId++, username, password, realName);
        else u = new Customer(nextUserId++, username, password, realName);
        users.push_back(u);
    }
}

// 保存订单到文件
void Inventory::saveOrders() {
    ofstream f(ORDER_FILE);
    if (!f.is_open()) return;
    for (auto o : orders) {
        f << o->getOrderId() << "|" << o->getCustomerId() << "|"
          << o->getTotalAmount() << "|" << (int)o->getStatus() << "\n";
    }
}

// 从文件加载订单
void Inventory::loadOrders() {
    ifstream f(ORDER_FILE);
    if (!f.is_open()) return;
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        // 格式：orderId|customerId|totalAmount|status
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1+1);
        size_t p3 = line.find('|', p2+1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;
        int oid = atoi(line.substr(0, p1).c_str());
        int cid = atoi(line.substr(p1+1, p2-p1-1).c_str());
        double total = atof(line.substr(p2+1, p3-p2-1).c_str());
        int st = atoi(line.substr(p3+1).c_str());
        Order* o = new Order(oid, cid, total);
        o->updateStatus((OrderStatus)st);
        orders.push_back(o);
        if (oid >= nextOrderId) nextOrderId = oid + 1;
    }
}

// 初始化示例数据（每次启动时调用，确保管理员账号存在且密码正确）
void Inventory::initSampleData() {
    // 检查管理员账号是否存在，不存在则创建
    bool adminExists = false;
    for (auto u : users) {
        if (u->getUsername() == "admin") {
            adminExists = true;
            // 强制重置管理员密码
            u->setPassword("admin123");
            break;
        }
    }
    if (!adminExists) {
        users.push_back(new Admin(nextUserId++, "admin", "admin123", "系统管理员"));
    }

    // 检查示例顾客是否存在
    bool customerExists = false;
    for (auto u : users) {
        if (u->getUsername() == "customer1") {
            customerExists = true;
            break;
        }
    }
    if (!customerExists) {
        users.push_back(new Customer(nextUserId++, "customer1", "123456", "张三"));
    }
    // 添加示例商品
    if (products.empty()) {
        products.push_back(new Book(nextProductId++, "C++ Primer", 89.0, 20, "C++经典教程", "Stanley Lippman", 1000));
        products.push_back(new Book(nextProductId++, "设计模式", 59.0, 15, "GOF设计模式", "Erich Gamma", 254));
        products.push_back(new Electronics(nextProductId++, "iPhone 15", 5999.0, 10, "苹果手机", "Apple", 12));
        products.push_back(new Electronics(nextProductId++, "小米14", 3999.0, 8, "小米旗舰", "Xiaomi", 12));
        products.push_back(new Clothing(nextProductId++, "纯棉T恤", 99.0, 50, "舒适纯棉", "L", "纯棉"));
        products.push_back(new Clothing(nextProductId++, "牛仔裤", 199.0, 30, "经典直筒", "32", "牛仔布"));
    }
    cout << "示例数据初始化完成!\n";
    cout << "管理员账号: admin / 密码: admin123\n";
    cout << "顾客账号:   customer1 / 密码: 123456\n";
}

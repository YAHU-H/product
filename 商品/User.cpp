#include "User.h"
#include "Inventory.h"
#include <limits>
using namespace std;

// 用户基类构造函数
User::User(int id, const string& u, const string& p,
             const string& n, UserRole r)
    : id(id), username(u), password(p), realName(n), role(r) {}
User::~User() {}

// 序列化用户基本信息
string User::serialize() const {
    return to_string(id) + "|" + username + "|" + password + "|" + realName;
}

// 反序列化用户（根据角色创建对应对象）
User* User::deserialize(const string& data, UserRole role) {
    vector<string> parts;
    size_t start = 0, pos = data.find('|');
    while (pos != string::npos) {
        parts.push_back(data.substr(start, pos - start));
        start = pos + 1; pos = data.find('|', start);
    }
    parts.push_back(data.substr(start));
    if (parts.size() >= 4) {
        int id = stoi(parts[0]);
        if (role == UserRole::ADMIN)
            return new Admin(id, parts[1], parts[2], parts[3]);
        else
            return new Customer(id, parts[1], parts[2], parts[3]);
    }
    return nullptr;
}

// ===== 管理员类实现 =====

Admin::Admin(int id, const string& u, const string& p, const string& n)
    : User(id, u, p, n, UserRole::ADMIN) {}

// 显示管理员菜单
void Admin::displayMenu() const {
    cout << "\n========== 管理员菜单 ==========\n"
         << "1.添加商品  2.删除商品  3.修改商品\n"
         << "4.查看所有商品  5.低库存预警  6.查看所有订单\n"
         << "7.更新订单状态  8.销售报表  0.退出登录\n"
         << "===================================\n选择: ";
}

// 处理管理员菜单选择
bool Admin::handleChoice(int c, Inventory& inv) {
    switch(c) {
        case 1: addProduct(inv); break;
        case 2: deleteProduct(inv); break;
        case 3: modifyProduct(inv); break;
        case 4: viewAllProducts(inv); break;
        case 5: viewLowStockAlerts(inv); break;
        case 6: viewAllOrders(inv); break;
        case 7: updateOrderStatus(inv); break;
        case 8: viewSalesReport(inv); break;
        case 0: return false;
        default: cout << "无效选择!\n";
    }
    return true;
}

// 添加商品
void Admin::addProduct(Inventory& inv) {
    cout << "\n--- 添加商品 ---\n类型: 1.图书  2.电子产品  3.服装\n选择: ";
    int t; cin >> t; cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (t < 1 || t > 3) { cout << "无效类型!\n"; return; }

    string name, desc; double price; int stock;
    cout << "名称: "; getline(cin, name);
    cout << "单价: "; cin >> price;
    cout << "库存: "; cin >> stock;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "描述: "; getline(cin, desc);

    Product* p = nullptr;
    if (t == 1) {
        string author; int pages;
        cout << "作者: "; getline(cin, author);
        cout << "页数: "; cin >> pages;
        p = new Book(inv.getNextProductId(), name, price, stock, desc, author, pages);
    } else if (t == 2) {
        string brand; int warranty;
        cout << "品牌: "; getline(cin, brand);
        cout << "保修(月): "; cin >> warranty;
        p = new Electronics(inv.getNextProductId(), name, price, stock, desc, brand, warranty);
    } else {
        string size, material;
        cout << "尺码: "; getline(cin, size);
        cout << "材质: "; getline(cin, material);
        p = new Clothing(inv.getNextProductId(), name, price, stock, desc, size, material);
    }
    if (p) { inv.addProduct(p); cout << "添加成功! ID:" << p->getId() << endl; }
}

// 删除商品
void Admin::deleteProduct(Inventory& inv) {
    cout << "\n商品ID: "; int id; cin >> id;
    cout << (inv.removeProduct(id) ? "删除成功!\n" : "未找到!\n");
}

// 修改商品
void Admin::modifyProduct(Inventory& inv) {
    cout << "\n商品ID: "; int id; cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Product* p = inv.findProductById(id);
    if (!p) { cout << "未找到!\n"; return; }
    p->display();

    cout << "\n新名称(留空不变): "; string input; getline(cin, input);
    if (!input.empty()) p->setName(input);

    cout << "新单价(-1不变): "; double price; cin >> price;
    if (price >= 0) p->setPrice(price);

    cout << "新库存(-1不变): "; int stock; cin >> stock;
    if (stock >= 0) p->setStock(stock);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "新描述(输-不变): "; getline(cin, input);
    if (input != "-") p->setDescription(input);

    cout << "设置折扣? (1.是 0.否): "; int sd; cin >> sd;
    if (sd == 1) {
        cout << "折扣类型(1.百分比 2.批量): "; int dt; cin >> dt;
        if (dt == 1) {
            cout << "折扣率(0.0~1.0): "; double rate; cin >> rate;
            p->setDiscountRate(rate); p->setDiscountType(DiscountType::PERCENTAGE);
        } else { p->setDiscountType(DiscountType::BULK); }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "修改成功!\n";
}

void Admin::viewAllProducts(Inventory& inv) { inv.displayAllProducts(); }

// 查看低库存预警
void Admin::viewLowStockAlerts(Inventory& inv) {
    cout << "\n--- 低库存预警 ---\n";
    auto list = inv.getLowStockProducts();
    if (list.empty()) cout << "库存充足!\n";
    else { for (auto p : list) p->display(); cout << "共" << list.size() << "件需补货\n"; }
}

void Admin::viewAllOrders(Inventory& inv) { inv.displayAllOrders(); }

// 更新订单状态
void Admin::updateOrderStatus(Inventory& inv) {
    cout << "\n订单ID: "; int oid; cin >> oid;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Order* o = inv.findOrderById(oid);
    if (!o) { cout << "未找到!\n"; return; }
    o->display();
    cout << "\n1.已付款  2.已发货  3.已完成\n选择: ";
    int s; cin >> s;
    if (s == 1) o->updateStatus(OrderStatus::PAID);
    else if (s == 2) o->updateStatus(OrderStatus::SHIPPED);
    else if (s == 3) o->updateStatus(OrderStatus::COMPLETED);
    else { cout << "无效!\n"; return; }
    cout << "状态已更新!\n";
}

void Admin::viewSalesReport(Inventory& inv) { inv.displaySalesReport(); }

// ===== 顾客类实现 =====

Customer::Customer(int id, const string& u, const string& p, const string& n)
    : User(id, u, p, n, UserRole::CUSTOMER) {}

// 显示顾客菜单
void Customer::displayMenu() const {
    cout << "\n========== 顾客菜单 ==========\n"
         << "1.浏览商品  2.搜索商品  3.商品详情\n"
         << "4.加入购物车  5.查看购物车  6.移除购物车\n"
         << "7.结算下单  8.我的订单  0.退出登录\n"
         << "===================================\n选择: ";
}

// 处理顾客菜单选择
bool Customer::handleChoice(int c, Inventory& inv) {
    switch(c) {
        case 1: inv.displayAllProducts(); break;
        case 2: {
            cout << "关键词: "; string k;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, k); inv.searchProducts(k); break;
        }
        case 3: {
            cout << "商品ID: "; int pid; cin >> pid;
            Product* p = inv.findProductById(pid);
            if (p) p->display(); else cout << "未找到!\n";
            break;
        }
        case 4: addToCart(inv); break;
        case 5: viewCart(inv); break;
        case 6: removeFromCart(inv); break;
        case 7: checkout(inv); break;
        case 8: viewMyOrders(inv); break;
        case 0: return false;
        default: cout << "无效选择!\n"; break;
    }
    return true;
}

// 加入购物车
void Customer::addToCart(Inventory& inv) {
    cout << "\n商品ID: "; int pid; cin >> pid;
    Product* p = inv.findProductById(pid);
    if (!p) { cout << "未找到!\n"; return; }
    p->display();
    cout << "数量: "; int qty; cin >> qty;
    if (qty <= 0 || qty > p->getStock()) { cout << "数量无效!\n"; return; }
    for (auto& item : cart)
        if (item.productId == pid) { item.quantity += qty; cout << "购物车已更新!\n"; return; }
    cart.push_back({pid, qty});
    cout << "已加入购物车!\n";
}

// 查看购物车
void Customer::viewCart(Inventory& inv) const {
    if (cart.empty()) { cout << "\n购物车为空!\n"; return; }
    cout << "\n--- 购物车 ---\n";
    double total = 0;
    for (size_t i = 0; i < cart.size(); ++i) {
        Product* p = inv.findProductById(cart[i].productId);
        if (p) {
            double sub = p->calculateDiscountPrice(cart[i].quantity);
            cout << i+1 << ". " << p->getName() << " x" << cart[i].quantity
                 << " = ￥" << sub << endl;
            total += sub;
        }
    }
    cout << "总计: ￥" << total << endl;
}

// 移除购物车项
void Customer::removeFromCart(Inventory& inv) {
    if (cart.empty()) { cout << "购物车为空!\n"; return; }
    viewCart(inv);
    cout << "移除序号(0取消): "; int i; cin >> i;
    if (i > 0 && i <= (int)cart.size()) { cart.erase(cart.begin() + i - 1); cout << "已移除!\n"; }
}

// 结算下单
void Customer::checkout(Inventory& inv) {
    if (cart.empty()) { cout << "\n购物车为空!\n"; return; }
    double total = 0;
    cout << "\n--- 结算 ---\n";
    for (size_t i = 0; i < cart.size(); ++i) {
        Product* p = inv.findProductById(cart[i].productId);
        if (p) {
            double sub = p->calculateDiscountPrice(cart[i].quantity);
            cout << i+1 << ". " << p->getName() << " x" << cart[i].quantity
                 << " = ￥" << sub << endl;
            total += sub;
        }
    }
    cout << "总计: ￥" << total << endl;
    cout << "确认下单? (1.是 0.否): ";
    int cf; cin >> cf;
    if (cf != 1) return;

    Order* order = new Order(inv.getNextOrderId(), id, total);
    for (const auto& item : cart) {
        Product* p = inv.findProductById(item.productId);
        if (p) {
            order->addItem(item.productId, p->getName(), p->getPrice(), item.quantity,
                           p->calculateDiscountPrice(item.quantity));
            p->reduceStock(item.quantity);
        }
    }
    inv.addOrder(order);
    myOrderIds.push_back(order->getOrderId());
    cart.clear();
    cout << "下单成功! 订单ID:" << order->getOrderId() << endl;
}

// 查看我的订单
void Customer::viewMyOrders(Inventory& inv) const {
    if (myOrderIds.empty()) { cout << "\n暂无订单!\n"; return; }
    cout << "\n--- 我的订单 ---\n";
    for (int oid : myOrderIds) {
        Order* o = inv.findOrderById(oid);
        if (o) { o->display(); cout << "---------------------\n"; }
    }
}

// 顾客序列化（覆盖父类，追加订单ID列表）
string Customer::serialize() const {
    string s = User::serialize() + "|";
    for (size_t i = 0; i < myOrderIds.size(); ++i) {
        if (i > 0) s += ",";
        s += to_string(myOrderIds[i]);
    }
    return s;
}

#include "Product.h"
#include <sstream>
#include <vector>
using namespace std;

// 构造函数：初始化商品基本信息
Product::Product(int id, const string& name, double price, int stock, const string& desc)
    : id(id), name(name), price(price), stock(stock), description(desc),
      discountRate(0.0), discountType(DiscountType::NONE) {}
Product::~Product() {}

// 计算折扣价（基类默认实现：百分比折扣）
double Product::calculateDiscountPrice(int qty) const {
    if (discountType == DiscountType::PERCENTAGE)
        return price * (1.0 - discountRate) * qty;
    return price * qty;
}

// 设置折扣率（限制在0~1之间）
void Product::setDiscountRate(double rate) {
    if (rate >= 0.0 && rate <= 1.0) discountRate = rate;
}

// 减少库存，返回是否成功
bool Product::reduceStock(int qty) {
    if (qty <= 0 || qty > stock) return false;
    stock -= qty; return true;
}

// 增加库存
void Product::increaseStock(int qty) {
    if (qty > 0) stock += qty;
}

// ===== 图书类实现 =====

Book::Book(int id, const string& name, double price, int stock,
           const string& desc, const string& author, int pages)
    : Product(id, name, price, stock, desc), author(author), pages(pages) {
    type = ProductType::BOOK;
}

// 显示图书信息
void Book::display() const {
    cout << "[图书] ID:" << id << " 名称:" << name
         << " 作者:" << author << " 页数:" << pages
         << " 价格:￥" << fixed << setprecision(2) << price
         << " 库存:" << stock << endl;
}

// 获取图书特有信息（用于序列化）
string Book::getDetails() const {
    return author + "|" + to_string(pages);
}

// 图书折扣策略：满100减20
double Book::calculateDiscountPrice(int qty) const {
    double total = price * qty;
    if (discountType == DiscountType::PERCENTAGE)
        return total * (1.0 - discountRate);
    if (total >= 100.0)
        return total - (int)(total / 100) * 20.0;
    return total;
}

// ===== 电子产品类实现 =====

Electronics::Electronics(int id, const string& name, double price, int stock,
                         const string& desc, const string& brand, int warranty)
    : Product(id, name, price, stock, desc), brand(brand), warrantyMonths(warranty) {
    type = ProductType::ELECTRONICS;
}

// 显示电子产品信息
void Electronics::display() const {
    cout << "[电子产品] ID:" << id << " 名称:" << name
         << " 品牌:" << brand << " 保修:" << warrantyMonths << "个月"
         << " 价格:￥" << fixed << setprecision(2) << price
         << " 库存:" << stock << endl;
}

// 获取电子产品特有信息
string Electronics::getDetails() const {
    return brand + "|" + to_string(warrantyMonths);
}

// 电子产品折扣策略：买2件打85折
double Electronics::calculateDiscountPrice(int qty) const {
    double total = price * qty;
    if (discountType == DiscountType::PERCENTAGE)
        return total * (1.0 - discountRate);
    if (qty >= 2) return total * 0.85;
    return total;
}

// ===== 服装类实现 =====

Clothing::Clothing(int id, const string& name, double price, int stock,
                   const string& desc, const string& size, const string& material)
    : Product(id, name, price, stock, desc), size(size), material(material) {
    type = ProductType::CLOTHING;
}

// 显示服装信息
void Clothing::display() const {
    cout << "[服装] ID:" << id << " 名称:" << name
         << " 尺码:" << size << " 材质:" << material
         << " 价格:￥" << fixed << setprecision(2) << price
         << " 库存:" << stock << endl;
}

// 获取服装特有信息
string Clothing::getDetails() const {
    return size + "|" + material;
}

// 服装折扣策略：买4件送1件（即付3件钱）
double Clothing::calculateDiscountPrice(int qty) const {
    double total = price * qty;
    if (discountType == DiscountType::PERCENTAGE)
        return total * (1.0 - discountRate);
    if (qty >= 4) return price * (qty - qty / 4);
    return total;
}

// ===== 序列化/反序列化 =====

// 将商品对象序列化为字符串（用于文件存储）
string Product::serialize() const {
    string s = to_string(id) + "|" + name + "|"
               + to_string(price) + "|" + to_string(stock) + "|"
               + description + "|" + to_string((int)type) + "|"
               + getDetails() + "|"
               + to_string(discountRate) + "|"
               + to_string((int)discountType);
    return s;
}

// 从字符串反序列化为商品对象
Product* Product::deserialize(const string& data) {
    // 格式：id|name|price|stock|desc|type|detail1|detail2|discountRate|discountType
    vector<string> parts;
    size_t start = 0, pos = data.find('|');
    while (pos != string::npos) {
        parts.push_back(data.substr(start, pos - start));
        start = pos + 1; pos = data.find('|', start);
    }
    parts.push_back(data.substr(start));
    if (parts.size() < 10) return nullptr;

    int id = stoi(parts[0]), stock = stoi(parts[3]);
    double price = stod(parts[2]);
    double dr = stod(parts[8]);
    int dt = stoi(parts[9]);
    int type = stoi(parts[5]);

    Product* p = nullptr;
    if (type == 0) { // 图书
        p = new Book(id, parts[1], price, stock, parts[4], parts[6], stoi(parts[7]));
    } else if (type == 1) { // 电子产品
        p = new Electronics(id, parts[1], price, stock, parts[4], parts[6], stoi(parts[7]));
    } else { // 服装
        p = new Clothing(id, parts[1], price, stock, parts[4], parts[6], parts[7]);
    }
    if (p) { p->setDiscountRate(dr); p->setDiscountType((DiscountType)dt); }
    return p;
}

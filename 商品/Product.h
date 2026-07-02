#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// 商品类型枚举
enum class ProductType { BOOK, ELECTRONICS, CLOTHING };
// 折扣类型枚举
enum class DiscountType { NONE, PERCENTAGE, FIXED, BULK };

// 商品基类（抽象类）
class Product {
protected:
    int id;                 // 商品ID
    string name;            // 商品名称
    double price;           // 单价
    int stock;              // 库存数量
    string description;     // 商品描述
    double discountRate;    // 折扣率
    DiscountType discountType; // 折扣类型

public:
    Product(int id, const string& name, double price, int stock, const string& desc);
    virtual ~Product();

    // 纯虚函数（子类必须实现）
    virtual void display() const = 0;           // 显示商品信息
    virtual ProductType getType() const = 0;    // 获取商品类型
    virtual string getDetails() const = 0;      // 获取子类特有信息

    // 虚函数（子类可重写）
    virtual double calculateDiscountPrice(int qty = 1) const;

    // Getter
    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }
    string getDescription() const { return description; }
    double getDiscountRate() const { return discountRate; }
    DiscountType getDiscountType() const { return discountType; }

    // Setter
    void setName(const string& n) { name = n; }
    void setPrice(double p) { price = p; }
    void setStock(int s) { stock = s; }
    void setDescription(const string& d) { description = d; }
    void setDiscountRate(double rate);
    void setDiscountType(DiscountType t) { discountType = t; }

    // 库存操作
    bool reduceStock(int qty);      // 减少库存，返回是否成功
    void increaseStock(int qty);    // 增加库存

    // 纯虚函数：是否需要补货
    virtual bool needsRestock() const = 0;
    virtual int getRestockThreshold() const = 0;

    // 序列化/反序列化（用于文件存储）
    string serialize() const;
    static Product* deserialize(const string& data);

protected:
    ProductType type;  // 商品类型（子类构造时设置）
};

// 图书类
class Book : public Product {
private:
    string author;  // 作者
    int pages;      // 页数
public:
    Book(int id, const string& name, double price, int stock,
         const string& desc, const string& author, int pages);
    void display() const override;
    ProductType getType() const override { return ProductType::BOOK; }
    string getDetails() const override;
    double calculateDiscountPrice(int qty = 1) const override;
    bool needsRestock() const override { return stock < 5; }
    int getRestockThreshold() const override { return 5; }
    string getAuthor() const { return author; }
    int getPages() const { return pages; }
};

// 电子产品类
class Electronics : public Product {
private:
    string brand;           // 品牌
    int warrantyMonths;     // 保修期（月）
public:
    Electronics(int id, const string& name, double price, int stock,
                const string& desc, const string& brand, int warranty);
    void display() const override;
    ProductType getType() const override { return ProductType::ELECTRONICS; }
    string getDetails() const override;
    double calculateDiscountPrice(int qty = 1) const override;
    bool needsRestock() const override { return stock < 3; }
    int getRestockThreshold() const override { return 3; }
    string getBrand() const { return brand; }
    int getWarrantyMonths() const { return warrantyMonths; }
};

// 服装类
class Clothing : public Product {
private:
    string size;       // 尺码
    string material;   // 材质
public:
    Clothing(int id, const string& name, double price, int stock,
             const string& desc, const string& size, const string& material);
    void display() const override;
    ProductType getType() const override { return ProductType::CLOTHING; }
    string getDetails() const override;
    double calculateDiscountPrice(int qty = 1) const override;
    bool needsRestock() const override { return stock < 10; }
    int getRestockThreshold() const override { return 10; }
    string getSize() const { return size; }
    string getMaterial() const { return material; }
};

#endif

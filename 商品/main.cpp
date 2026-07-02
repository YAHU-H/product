#include "Inventory.h"
#include <limits>
#include <direct.h>
using namespace std;

// 清屏（跨平台）
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// 暂停等待用户按Enter
void pause() {
    cout << "\n按Enter继续...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int main() {
    // 切换到程序所在目录（确保数据文件保存在正确位置）
    _chdir("E:/编程/ProductInventorySystem");

    // 显示当前工作目录
    char buf[512];
    _getcwd(buf, sizeof(buf));
    cout << "当前目录: " << buf << endl;
    cout << "数据文件: products.txt / users.txt / orders.txt\n" << endl;

    Inventory inv;
    cout << "正在加载数据...\n";
    inv.loadAllData();

    // 确保管理员和示例顾客账号存在且密码正确
    inv.initSampleData();
    inv.saveAllData();  // 保存（含可能的密码更新）

    bool run = true;
    while (run) {
        clearScreen();
        cout << "========================================\n"
             << "      商品库存模拟系统 v1.0\n"
             << "========================================\n"
             << "1.登录    2.注册    0.退出\n"
             << "========================================\n选择: ";
        int c; cin >> c;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (c == 0) {
            inv.saveAllData();
            cout << "数据已保存，再见!\n";
            break;
        }

        // 注册新顾客
        if (c == 2) {
            string u, p, n;
            cout << "\n用户名: "; getline(cin, u);
            cout << "密码: "; getline(cin, p);
            cout << "姓名: "; getline(cin, n);
            if (inv.registerCustomer(u, p, n))
                cout << "注册成功!\n";
            else
                cout << "注册失败!用户名已存在\n";
            pause(); continue;
        }

        // 登录
        if (c == 1) {
            string u, p;
            cout << "\n用户名: "; getline(cin, u);
            cout << "密码: "; getline(cin, p);
            User* user = inv.login(u, p);
            if (!user) {
                cout << "用户名或密码错误!\n";
                pause(); continue;
            }
            cout << "\n登录成功! 欢迎, " << user->getRealName()
                 << "(" << user->getRoleString() << ")\n";
            pause();

            // 进入用户菜单循环
            bool inMenu = true;
            while (inMenu) {
                clearScreen();
                user->displayMenu();
                int mc; cin >> mc;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                inMenu = user->handleChoice(mc, inv);
                if (inMenu) pause();
            }
            inv.saveAllData();
            cout << "已退出登录\n";
            pause();
        }
    }
    return 0;
}

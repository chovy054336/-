#include <iostream>
#include <cmath>
#include <iomanip> 

using namespace std;

// 最大测段数限制
const int max_duanshu = 100;

class shuizhunpingcha {
public:
    // 构造函数,初始化数据
    shuizhunpingcha() {
        duanshu = 0;
        cezhanshu = 0;
        bihecha = 0.0;
        yunxu_bihecha = 0.0;
    }

    // 1. 输入数据：已知点高程、测段信息
    void shurushuju() {
        cout << "闭合水准环平差数据输入" << endl;
        // 输入唯一的那个已知点的高程
        cout << "请输入已知点A的高程：";
        cin >> yizhidiangaocheng;

        // 输入测段数
        cout << "请输入测段数，不可超过" << max_duanshu << "段：";
        cin >> duanshu;
        //只要输入的数据不合理就一直要求输入，输入了合理数据就跳出循环
        while (duanshu > max_duanshu || duanshu <= 0) {
            cout << "输入无效，请重新输入测段数：";
            cin >> duanshu;
        }

        // 输入每个测段的起点、终点、高差、测站数，由于换行不好换我直接写这里了
        cout << "\n请依次输入每个测段的信息（格式：起点 终点 高差(m) 测站数）：" << endl;
        for (int i = 0; i < duanshu; i++) {
            cout << "测段 " << i + 1 << "：";
            cin >> qidianmingcheng[i] >> zhongdianmingcheng[i] >> gaocha[i] >> gecezhanshu[i];
            cezhanshu += gecezhanshu[i]; // 累加总测站数
        }
    }

    // 2. 计算高差闭合差和容许闭合差
    bool jisuanbihecha() {
        // 直接累加了
        bihecha = 0.0;
        for (int i = 0; i < duanshu; i++) {
            bihecha += gaocha[i];
        }

        // 计算容许合差，单位为mm，转成m
        yunxu_bihecha = 12.0 * sqrt(cezhanshu) / 1000.0;

        // 输出闭合差信息
        cout << "\n 闭合差计算结果" << endl;
        // 保留4位小数
        cout << fixed << setprecision(4);
        cout << "高差闭合差 = " << bihecha << " m" << endl;
        cout << "容许闭合差 = ±" << yunxu_bihecha << " m" << endl;

        // 判断数据是正确
        if (fabs(bihecha) > yunxu_bihecha) {
            cout << "闭合差超限，请重新输入" << endl;
            return false;
        }
        else {
            cout << "闭合差符合要求，开始平差计算" << endl;
            return true;
        }
    }

    // 3. 计算各测段改正数和各点高程
    void jisangaizhengshu() {
        // 按测站数分配改正数
        double zonggaizhengshu = 0.0;
        for (int i = 0; i < duanshu; i++) {
            gaizhengshu[i] = -bihecha * gecezhanshu[i] / cezhanshu;
            zonggaizhengshu += gaizhengshu[i];
            // 计算修正高差
            gaizhenghougaocha[i] = gaocha[i] + gaizhengshu[i];
        }

        // 计算各点高程：从已知点开始，逐段累加
        gaocheng[0] = yizhidiangaocheng;
        for (int i = 0; i < duanshu; i++) {
            gaocheng[i + 1] = gaocheng[i] + gaizhenghougaocha[i];
        }
    }

    // 4. 输出平差结果
    void shuchujieguo() {
        cout << "\n平差最终结果" << endl;
        cout << fixed << setprecision(4);

        // 输出测段改正数和改正后高差
        cout << "\n测段平差信息" << endl;
        cout << left << setw(8) << "测段" << setw(8) << "起点" << setw(8) << "终点"
            << setw(12) << "原高差(m)" << setw(12) << "改正数(m)" << setw(14) << "改正后高差(m)" << endl;
        for (int i = 0; i < duanshu; i++) {
            cout << left << setw(8) << i + 1 << setw(8) << qidianmingcheng[i] << setw(8) << zhongdianmingcheng[i]
                << setw(12) << gaocha[i] << setw(12) << gaizhengshu[i] << setw(14) << gaizhenghougaocha[i] << endl;
        }

        // 输出各点高程
        cout << "\n各点高程" << endl;
        cout << left << setw(8) << "点号" << setw(12) << "高程(m)" << endl;
        cout << left << setw(8) << "A" << setw(12) << gaocheng[0] << endl;
        for (int i = 0; i < duanshu; i++) {
            cout << left << setw(8) << zhongdianmingcheng[i] << setw(12) << gaocheng[i + 1] << endl;
        }
    }

private:

    double yizhidiangaocheng;
    int duanshu;
    int cezhanshu;
    double bihecha;
    double yunxu_bihecha;


    char qidianmingcheng[max_duanshu][20]; // 起点名称
    char zhongdianmingcheng[max_duanshu][20];   // 终点名称
    double gaocha[max_duanshu]; // 各测段高差
    int gecezhanshu[max_duanshu];          // 各测段的测站数（已修改）
    double gaizhengshu[max_duanshu];     // 各测段改正数
    double gaizhenghougaocha[max_duanshu]; // 改正后高差
    double gaocheng[max_duanshu + 1];  // 各点高程
};

// 主函数：流程控制
int main() {
    shuizhunpingcha pingcha;

    // 1. 输入数据
    pingcha.shurushuju();

    // 2. 如果数据有误就结束程序
    if (!pingcha.jisuanbihecha()) {
        return 0;
    }

    // 3. 计算改正数和高程
    pingcha.jisangaizhengshu();

    // 4. 输出结果
    pingcha.shuchujieguo();

    return 0;
}
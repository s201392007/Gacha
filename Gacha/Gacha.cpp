#include <iostream>
#include <random>
#include <string>
#include <iomanip>

// 抽卡結果結構
struct CardResult {
    int numR   = 0;
    int numSR  = 0;
    int numSSR = 0;
};

// 抽卡函式：回傳結果結構
CardResult drawCards(int count, std::mt19937& rng) {
    std::uniform_real_distribution<double> dist(0.0, 100.0);
    CardResult result;

    for (int i = 0; i < count; ++i) {
        double rand = dist(rng);
        if      (rand < 70.0) result.numR++;
        else if (rand < 95.0) result.numSR++;
        else                  result.numSSR++;
    }
    return result;
}

// 印出抽卡結果（含簡易機率統計）
void printResult(const CardResult& r, int total) {
    std::cout << "\n========== 抽卡結果 ==========\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << " R   卡：" << r.numR
              << " 張  (" << (r.numR   * 100.0 / total) << "%)\n";
    std::cout << " SR  卡：" << r.numSR
              << " 張  (" << (r.numSR  * 100.0 / total) << "%)\n";
    std::cout << " SSR 卡：" << r.numSSR
              << " 張  (" << (r.numSSR * 100.0 / total) << "%)\n";
    std::cout << "==============================\n";
}

int main() {
    // 使用 random_device 作為種子，比 rand() 更隨機
    std::random_device rd;
    std::mt19937 rng(rd());

    std::cout << "====== 歡迎來到抽卡機！======\n";

    while (true) {
        std::cout << "\n請輸入要抽幾張卡片 (1~10)，輸入 0 離開：";

        int count;
        if (!(std::cin >> count)) {          // 非整數輸入處理
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "無效輸入，請輸入數字！\n";
            continue;
        }

        if (count == 0) {
            std::cout << "感謝遊玩，掰掰！\n";
            break;
        }

        if (count < 1 || count > 10) {
            std::cout << "無效輸入，請輸入 1~10 之間的數字！\n";
            continue;
        }

        CardResult result = drawCards(count, rng);
        printResult(result, count);

        std::cout << "\n繼續抽卡請輸入 1，離開請輸入 0：";
        int choice;
        if (!(std::cin >> choice) || (choice != 0 && choice != 1)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "輸入有誤，視為離開。\n";
            break;
        }
        if (choice == 0) {
            std::cout << "感謝遊玩，掰掰！\n";
            break;
        }
    }

    return 0;
}

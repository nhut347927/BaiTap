#include "order.h"
#include "receipt_tools.h"

#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

void showFile(const char* path) {
    std::FILE* file = std::fopen(path, "r");
    if (file == nullptr) {
        std::cout << "(cannot open " << path << ")\n";
        return;
    }
    char line[256];
    int lines = 0;
    while (std::fgets(line, sizeof line, file) != nullptr) {
        std::cout << line;
        lines = lines + 1;
    }
    std::fclose(file);
    std::cout << "(" << lines << " lines)\n";
}

int main() {
    // Phần 5: vector & string
    std::vector<int> prices{32000, 29000, 35000};
    prices.push_back(25000);          // bánh mì
    std::cout << prices.size() << " prices\n";

    kmin::Order table{0, 0};
    kmin::addAll(table, prices);
    std::cout << kmin::describe(table) << '\n';

    std::vector<int> typo{32000, -29000};
    std::cout << std::boolalpha << kmin::addAll(table, typo) << '\n';
    std::cout << kmin::describe(table) << '\n';

    std::string barista = "Lan";
    std::string footer = "Served by " + barista;
    footer += ". Cảm ơn!";
    std::cout << footer << '\n';
    std::cout << (barista == "Lan") << ' ' << (barista == "Minh") << '\n';

    // Phần 6: Biên lai & tệp
    kmin::Order table3{0, 0};
    kmin::addItem(table3, 32000, 2);  // hai bạc xỉu
    kmin::writeReceipt(table3, "table3.txt");
    showFile("table3.txt");

    kmin::Order table5{0, 0};
    kmin::addItem(table5, 29000, 1);  // một cà phê sữa
    kmin::writeReceipt(table5, "table5.txt");
    showFile("table5.txt");

    std::cout << kmin::writeReceipt(table3, "no_such_dir/r.txt") << '\n';

    // Phần 7: Thử thách A & B
    std::cout << kmin::stampLine(3) << '\n';
    kmin::writeNote("note.txt", "Served by Lan. Cảm ơn!");
    showFile("note.txt");
    std::cout << kmin::writeNote("note2.txt", "") << '\n';

    return 0;
}

#include <cctype>
#include <fstream>
#include <iostream>

struct Counts {
    std::size_t lines {};
    std::size_t words {};
    std::size_t bytes {};
};

Counts count(std::istream& in) {
    Counts result;
    char ch {};
    bool inWord = false;
    while (in.get(ch)) {
        if (ch == '\n') { result.lines++; }
        if (std::isspace(static_cast<unsigned char>(ch))) {
            inWord = false;
        } else if (!inWord) {
            inWord = true;
            result.words++;
        }
        result.bytes++;
    }
    return result;
}

void print(const Counts& c, const char* name) {
    std::cout << "lines: " << c.lines << ' '
              << "words: " << c.words << ' '
              << "bytes: " << c.bytes << ' '
              << name << '\n';
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print(count(std::cin), "");   // piped input
        return 0;
    }
    std::ifstream file(argv[1], std::ios::binary);
    if (!file) {
        std::cerr << "mywc: cannot open " << argv[1] << '\n';
        return 1;
    }
    print(count(file), argv[1]);      // file
    return 0;
}

#include <cctype>
#include <fstream>
#include <iostream>
#include <string_view>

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

void print(const Counts& c, const char* name, bool linesOnly) {
    std::cout << "lines: " << c.lines;
    if (!linesOnly) {
        std::cout << " words: " << c.words
                  << " bytes: " << c.bytes;
    }
    if (name) {
        std::cout << ' ' << name;
    }
    std::cout << '\n';
}

int main(int argc, char* argv[]) {
    bool linesOnly = false;
    const char* path = nullptr;

    for (int i = 1; i < argc; ++i) {
        if (std::string_view(argv[i]) == "-l") {
            linesOnly = true;
        } else {
            if (path != nullptr) {
                std::cerr << "mywc: only one file supported\n";
                return 1;
            }
            path = argv[i];
        }
    }

    if (path == nullptr) {
        print(count(std::cin), path, linesOnly);
        return 0;
    }
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "mywc: cannot open " << path << '\n';
        return 1;
    }
    print(count(file), path, linesOnly);
    return 0;
}
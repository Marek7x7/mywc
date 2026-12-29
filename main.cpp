#include <array>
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
    std::array<char, 64 * 1024> buf;
    bool inWord = false;

    while (in.read(buf.data(), buf.size()) || in.gcount() > 0) {
        const auto n = static_cast<std::size_t>(in.gcount());
        result.bytes += n;
        for (std::size_t i = 0; i < n; ++i) {
            const char ch = buf[i];
            if (ch == '\n') { result.lines++; }
            if (std::isspace(static_cast<unsigned char>(ch))) {
                inWord = false;
            } else if (!inWord) {
                inWord = true;
                result.words++;
            }
        }
    }
    return result;
}

void print(const Counts& c, const char* name,
           bool showLines, bool showWords, bool showBytes) {
    if (showLines) { std::cout << "lines: " << c.lines << ' '; }
    if (showWords) { std::cout << "words: " << c.words << ' '; }
    if (showBytes) { std::cout << "bytes: " << c.bytes << ' '; }
    if (name) { std::cout << name; }
    std::cout << '\n';
}

int main(int argc, char* argv[]) {
    bool showLines = false;
    bool showWords = false;
    bool showBytes = false;
    const char* path = nullptr;

    for (int i = 1; i < argc; ++i) {
        if (std::string_view(argv[i]) == "-l") {
            showLines = true;
        } else if (std::string_view(argv[i]) == "-w") {
            showWords = true;
        } else if (std::string_view(argv[i]) == "-c") {
            showBytes = true;
        } else {
            if (path != nullptr) {
                std::cerr << "mywc: only one file supported\n";
                return 1;
            }
            path = argv[i];
        }
    }

    if (!showLines && !showWords && !showBytes) {
        showLines = showWords = showBytes = true;
    }

    if (path == nullptr) {
        print(count(std::cin), path, showLines, showWords, showBytes);
        return 0;
    }
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "mywc: cannot open " << path << '\n';
        return 1;
    }
    print(count(file), path, showLines, showWords, showBytes);
    return 0;
}
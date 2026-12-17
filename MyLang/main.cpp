#include <filesystem>
#include <include/Lexer.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

std::string ReadFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path);
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();

    if (file.bad()) {
        throw std::runtime_error(
            "Failed to read file: " + path
        );
    }

    return buffer.str();
}


#include <iomanip>
#include <vector>

void PrintTokens(const std::vector<Lexer::Token::Struct>& tokens) {
    constexpr int indexWidth = 6;
    constexpr int typeWidth = 42;
    constexpr int valueWidth = 24;

    std::cout << '\n';

    std::cout
        << std::left
        << std::setw(indexWidth) << "INDEX"
        << std::setw(typeWidth) << "TYPE"
        << std::setw(valueWidth) << "VALUE"
        << "POSITION\n";

    std::cout << std::string(90, '-') << '\n';

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const auto& token = tokens[i];

        std::string value = token.text;

        // Делаем невидимые символы видимыми.
        for (char& c : value) {
            switch (c) {
            case '\n': c = ' '; break;
            case '\r': c = ' '; break;
            case '\t': c = ' '; break;
            }
        }

        if (value.length() > valueWidth - 4) {
            value = value.substr(0, valueWidth - 7) + "...";
        }

        std::cout
            << std::left
            << std::setw(indexWidth) << i
            << std::setw(typeWidth)
            << Lexer::TokenTypeToString(token.type)
            << std::setw(valueWidth)
            << value
            << token.pos.line + 1 << ':'
            << token.pos.column + 1
            << '\n';
    }

    std::cout << std::string(90, '-') << '\n';
    std::cout << "Total tokens: " << tokens.size() << "\n\n";
}

namespace fs = std::filesystem;

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << argv[0] << ": No filename given\n";
        return 1;
    }

    std::vector<fs::path> files;
    for (int i = 1; i < argc; ++i) {
        std::string filename = argv[i];
        if (!fs::exists(filename) || !fs::is_regular_file(filename)) {
            std::cerr << filename << ": No such file or it's directory\n";
            continue;
        }

        files.emplace_back(argv[i]);
    }

    if (files.empty())
        return 1;

    for (auto& file : files) {
        try {
            std::string source = ReadFile(file);

            Lexer::Class lexer;
            auto tokens = lexer.Tokenize(source);
            PrintTokens(tokens);
        }
        catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
            return 1;
        }
    }

}
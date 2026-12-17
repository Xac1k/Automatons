#include <Lexer.h>
#include <algorithm>
#include <sstream>

#include <utility>

namespace Lexer {
    LexerError::LexerError(const std::string& message, const std::string& source, const std::size_t cursor)
    : std::invalid_argument([&]() {
        std::size_t lineStart = source.rfind('\n', cursor == 0 ? 0 : cursor - 1);
        lineStart = lineStart == std::string::npos ? 0 : lineStart + 1;

        std::size_t lineEnd = source.find_first_of("\r\n", cursor);
        if (lineEnd == std::string::npos) lineEnd = source.size();
        const std::size_t lineNumber = 1 + static_cast<std::size_t>(std::count(source.begin(), source.begin() + std::min(cursor, source.size()), '\n'));
        const std::size_t column = std::min(cursor, source.size()) - lineStart + 1;
        const std::string line = source.substr(lineStart, lineEnd - lineStart);

        std::ostringstream out;
        out << "\033[1;31mLexer error\033[0m at line " << lineNumber << ", column " << column
            << ": " << message << "\n" << line << "\n" << std::string(column - 1, ' ') << "\033[1;31m^\033[0m";

        return out.str();
    }()) {}

    [[noreturn]] void Class::ThrowError(const std::string& message, const std::size_t errorCursor) const {
        throw LexerError(message, currentSource ? *currentSource : std::string{}, errorCursor);
    }

    std::vector<Token::Struct> Class::Tokenize(const std::string& source) {
        cursor = 0;
        position = {};
        tokens.clear();
        currentSource = &source;

        while (cursor < source.length()) {
            auto symbol = Current(source);

            if (std::isspace(static_cast<unsigned char>(symbol))) {
                SkipWhitespace(source);
                continue;
            }

            if (symbol == '#' || (symbol == '/' && Peek(source, 1) == '*')) {
                SkipComment(source);
                continue;
            }

            if (std::isdigit(static_cast<unsigned char>(symbol)) || (symbol == '.' && std::isdigit(Peek(source, 1)))) {
                TokenizeNumber(source);
                continue;
            }

            if (symbol == '"') {
                TokenizeString(source);
                continue;
            }

            if (symbol == 'f' && Peek(source, 1) == '"') {
                TokenizeFString(source);
                continue;
            }

            if (std::isalpha(static_cast<unsigned char>(symbol)) || symbol == '_') {
                TokenizeIdentifier(source);
                continue;
            }

            TokenizeOperator(source);
        }

        return tokens;
    }

    char Class::Current(const std::string& source) const {
        return source[cursor];
    }

    char Class::Peek(const std::string& source, const std::size_t offset) const {
        if (cursor + offset >= source.length())
            return '\0';

        return source[cursor + offset];
    }

    void Class::Advance(const std::string& source) {
        if (source[cursor] == '\n') {
            position.NewLine();
        } else {
            position.Inc();
        }

        cursor++;
    }

    void Class::SkipWhitespace(const std::string& source) {
        while (cursor < source.length()) {
            auto symbol = Current(source);
            if (std::isspace(static_cast<unsigned char>(symbol))) {
                Advance(source);
            } else break;
        }
    }

    void Class::SkipComment(const std::string& source) {
        if (Current(source) == '#') {
            auto pos = source.find_first_of("\n\r", cursor);
            if (pos == std::string::npos) {
                cursor = source.length();
                return;
            }

            while (cursor < pos) {
                Advance(source);
            }

            return;
        }

        const auto pos = source.find("*/", cursor);
        if (pos == std::string::npos) {
            ThrowError("Unterminated multiline comment (expected */)", cursor);
        }
        while (cursor < pos + 1) {
            Advance(source);
        }
    }

    void Class::TokenizeNumber(const std::string& source) {
        if (!std::isdigit(Current(source)))
            ThrowError("Number expected", cursor);

        auto start = position;
        std::string token;
        bool isFloat = false;

        auto SpanDigits = [&]() {
            while (cursor < source.length() && std::isdigit(static_cast<unsigned char>(Current(source)))) {
                token += Current(source);
                Advance(source);
            }
        };

        SpanDigits();
        if (Current(source) == '.') {
            token += Current(source);
            Advance(source);

            isFloat = true;

            SpanDigits();
        }

        AddToken(
            isFloat ? Token::Type::LIT_float : Token::Type::LIT_integer,
            token,
            start,
            position
        );
    }

    void Class::TokenizeIdentifier(const std::string& source) {
        auto CanStartWith = [](const unsigned char ch) {
            if (std::isalpha(ch) || ch == '_')
                return true;
            return false;
        };

        if (!CanStartWith(Current(source))) {
            ThrowError("Identifier expected", cursor);
        }

        auto CanContinueWith = [CanStartWith](const unsigned char ch) {
            if (CanStartWith(ch) || std::isdigit(ch))
                return true;
            return false;
        };

        const auto start = position;
        std::string token;
        while (cursor < source.length() && CanContinueWith(Current(source))) {
            token += Current(source);
            Advance(source);
        }

        auto it = Token::Keywords.find(token);

        if (it != Token::Keywords.end()) {
            AddToken(it->second, token, start, position);
        } else {
            AddToken(Token::Type::LIT_identifier, token, start, position);
        }
    }

    void Class::TokenizeString(const std::string& source) {
        if (Current(source) != '"')
            ThrowError("String expected", cursor);

        static constexpr auto ErrorMessage = "Unterminated escape sequence (expected an escaped character)";

        Advance(source);
        bool isEndFound = false;
        const auto start = position;
        std::string token;
        while (cursor < source.length()) {
            auto symbol = Current(source);

            if (symbol == '"') {
                isEndFound = true;
                Advance(source);
                break;
            }

            if (symbol == '\\') {
                Advance(source);

                if (cursor >= source.length())
                    ThrowError(ErrorMessage, cursor);

                token += Current(source);
                Advance(source);
                continue;
            }

            if (symbol == '\n')
                ThrowError(ErrorMessage, cursor);

            token += Current(source);
            Advance(source);
        }

        if (!isEndFound) {
            ThrowError(ErrorMessage, cursor);
        }


        AddToken(Token::Type::LIT_string, token, start, position);
    }

    void Class::TokenizeFString(const std::string& source) {
        if (Current(source) != 'f' || Peek(source) != '"')
            ThrowError("FString expected", cursor);

        auto start = position;

        Advance(source);
        Advance(source);

        AddToken(Token::Type::LIT_fstring_start, "f\"", start, position);

        std::string text;
        auto CommitText = [&]() {
            if (!text.empty()) {
                AddToken(Token::Type::LIT_fstring_text, text, start, position);
                text.clear();
            }
        };

        while (cursor < source.length()) {
            char symbol = Current(source);

            if (symbol == '"') {
                CommitText();

                start = position;
                Advance(source);

                AddToken(Token::Type::LIT_fstring_end, "\"", start, position);
                return;
            }

            if (symbol == '$' && Peek(source) == '{') {
                CommitText();

                start = position;
                Advance(source);
                Advance(source);

                AddToken(Token::Type::LIT_fstring_interpolation_start, "${", start, position);
                TokenizeInterpolation(source);

                continue;
            }

            if (symbol == '\\') {
                Advance(source);

                if (cursor >= source.length())
                    ThrowError("Unterminated escape sequence (expected an escaped character)", cursor);

                text += Current(source);
                Advance(source);
                continue;
            }

            text += symbol;
            Advance(source);
        }

        ThrowError("Unterminated FString (expected closing quote)", cursor);
    }

    void Class::TokenizeInterpolation(const std::string& source) {
        std::size_t braceDepth = 0;

        while (cursor < source.length()) {
            const char symbol = Current(source);

            if (symbol == '}' && braceDepth == 0) {
                const auto start = position;
                Advance(source);

                AddToken(Token::Type::LIT_fstring_interpolation_end, "}", start, position);
                return;
            }

            if (symbol == '}' && braceDepth > 0) {
                braceDepth--;
                TokenizeOperator(source);
                continue;
            }

            if (symbol == '{') {
                braceDepth++;
                TokenizeOperator(source);
                continue;
            }

            if (std::isspace(static_cast<unsigned char>(symbol))) {
                SkipWhitespace(source);
                continue;
            }

            if (std::isdigit(static_cast<unsigned char>(symbol))) {
                TokenizeNumber(source);
                continue;
            }

            if (symbol == '"') {
                TokenizeString(source);
                continue;
            }

            if (symbol == 'f' && Peek(source) == '"') {
                TokenizeFString(source);
                continue;
            }

            if (std::isalpha(static_cast<unsigned char>(symbol)) || symbol == '_') {
                TokenizeIdentifier(source);
                continue;
            }

            TokenizeOperator(source);
        }

        ThrowError("Unterminated FString interpolation (expected })", cursor);
    }

    void Class::TokenizeOperator(const std::string& source) {
        const auto start = position;
        const char symbol = Current(source);
        const char next = Peek(source);

        auto Emit = [&](const Token::Type type, const std::size_t length) {
            std::string text;

            for (std::size_t i = 0; i < length; i++) {
                text += Current(source);
                Advance(source);
            }

            AddToken(type, text, start, position);
        };

        if (cursor + 1 < source.length()) {
            if (symbol == '/' && next == '/') {
                Emit(Token::Type::ARITHMETIC_integer_division, 2);
                return;
            }

            if (symbol == '*' && next == '*') {
                Emit(Token::Type::ARITHMETIC_power, 2);
                return;
            }

            if (symbol == '|' && next == '|') {
                Emit(Token::Type::LOGICAL_or, 2);
                return;
            }

            if (symbol == '&' && next == '&') {
                Emit(Token::Type::LOGICAL_and, 2);
                return;
            }

            if (symbol == '=' && next == '=') {
                Emit(Token::Type::LOGICAL_equal, 2);
                return;
            }

            if (symbol == '!' && next == '=') {
                Emit(Token::Type::LOGICAL_not_equal, 2);
                return;
            }

            if (symbol == '>' && next == '=') {
                Emit(Token::Type::LOGICAL_greater_equal, 2);
                return;
            }

            if (symbol == '<' && next == '=') {
                Emit(Token::Type::LOGICAL_less_equal, 2);
                return;
            }

            if (symbol == '-' && next == '>') {
                Emit(Token::Type::OP_arrow, 2);
                return;
            }

            if (symbol == '=' && next == '>') {
                Emit(Token::Type::OP_fat_arrow, 2);
                return;
            }
        }

        switch (symbol) {
            case '=':
                Emit(Token::Type::OP_assign, 2);
                return;

            case '+':
                Emit(Token::Type::ARITHMETIC_plus, 1);
                return;

            case '-':
                Emit(Token::Type::ARITHMETIC_minus, 1);
                return;

            case '*':
                Emit(Token::Type::ARITHMETIC_multiply, 1);
                return;

            case '/':
                Emit(Token::Type::ARITHMETIC_division, 1);
                return;

            case '^':
                Emit(Token::Type::ARITHMETIC_power, 1);
                return;

            case '|':
                Emit(Token::Type::LOGICAL_or, 1);
                return;

            case '&':
                Emit(Token::Type::LOGICAL_and, 1);
                return;

            case '!':
                Emit(Token::Type::LOGICAL_not, 1);
                return;

            case '>':
                Emit(Token::Type::LOGICAL_greater, 1);
                return;

            case '<':
                Emit(Token::Type::LOGICAL_less, 1);
                return;

            case ';':
                Emit(Token::Type::DIVIDERS_semicolon, 1);
                return;

            case ':':
                Emit(Token::Type::DIVIDERS_colon, 1);
                return;

            case ',':
                Emit(Token::Type::DIVIDERS_comma, 1);
                return;

            case '.':
                Emit(Token::Type::DIVIDERS_dot, 1);
                return;

            case '(':
                Emit(Token::Type::DIVIDERS_left_parenthesis, 1);
                return;

            case ')':
                Emit(Token::Type::DIVIDERS_right_parenthesis, 1);
                return;

            case '[':
                Emit(Token::Type::DIVIDERS_left_square_bracket, 1);
                return;

            case ']':
                Emit(Token::Type::DIVIDERS_right_square_bracket, 1);
                return;

            case '{':
                Emit(Token::Type::DIVIDERS_left_curly_bracket, 1);
                return;

            case '}':
                Emit(Token::Type::DIVIDERS_right_curly_bracket, 1);
                return;

            default:
                ThrowError("Unexpected character: " + std::string(1, symbol), cursor);
        }
    }

    void Class::AddToken(const Token::Type type, std::string text, const Token::Position start, const Token::Position end) {
        tokens.push_back(Token::Struct{std::move(text), type, start, end});
    }
}

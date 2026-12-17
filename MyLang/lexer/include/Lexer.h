#pragma once
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>
#include "Token.h"

namespace Lexer {
    class LexerError : public std::invalid_argument {
    public:
        LexerError(const std::string& message, const std::string& source, std::size_t cursor);
    };

    inline std::string TokenTypeToString(Token::Type type) {
        switch (type) {
            case Token::Type::KW_module: return "KW_module";
            case Token::Type::KW_import: return "KW_import";
            case Token::Type::KW_export: return "KW_export";
            case Token::Type::KW_fn: return "KW_fn";
            case Token::Type::KW_if: return "KW_if";
            case Token::Type::KW_else: return "KW_else";
            case Token::Type::KW_elif: return "KW_elif";
            case Token::Type::KW_while: return "KW_while";
            case Token::Type::KW_for: return "KW_for";
            case Token::Type::KW_match: return "KW_match";
            case Token::Type::KW_return: return "KW_return";
            case Token::Type::KW_type: return "KW_type";
            case Token::Type::KW_throw: return "KW_throw";
            case Token::Type::KW_as: return "KW_as";

            case Token::Type::KW_auto: return "KW_auto";
            case Token::Type::KW_constexpr: return "KW_constexpr";
            case Token::Type::KW_const: return "KW_const";

            case Token::Type::LIT_integer: return "LIT_integer";
            case Token::Type::LIT_float: return "LIT_float";
            case Token::Type::LIT_string: return "LIT_string";
            case Token::Type::LIT_identifier: return "LIT_identifier";

            case Token::Type::ARITHMETIC_plus: return "ARITHMETIC_plus";
            case Token::Type::ARITHMETIC_minus: return "ARITHMETIC_minus";
            case Token::Type::ARITHMETIC_multiply: return "ARITHMETIC_multiply";
            case Token::Type::ARITHMETIC_division: return "ARITHMETIC_division";
            case Token::Type::ARITHMETIC_integer_division: return "ARITHMETIC_integer_division";
            case Token::Type::ARITHMETIC_power: return "ARITHMETIC_power";

            case Token::Type::OP_assign: return "OP_assign";

            case Token::Type::LOGICAL_or: return "LOGICAL_or";
            case Token::Type::LOGICAL_and: return "LOGICAL_and";
            case Token::Type::LOGICAL_not: return "LOGICAL_not";
            case Token::Type::LOGICAL_equal: return "LOGICAL_equal";
            case Token::Type::LOGICAL_not_equal: return "LOGICAL_not_equal";
            case Token::Type::LOGICAL_greater: return "LOGICAL_greater";
            case Token::Type::LOGICAL_less: return "LOGICAL_less";
            case Token::Type::LOGICAL_greater_equal: return "LOGICAL_greater_equal";
            case Token::Type::LOGICAL_less_equal: return "LOGICAL_less_equal";

            case Token::Type::OP_arrow: return "OP_arrow";
            case Token::Type::OP_fat_arrow: return "OP_fat_arrow";

            case Token::Type::DIVIDERS_semicolon: return "DIVIDERS_semicolon";
            case Token::Type::DIVIDERS_colon: return "DIVIDERS_colon";
            case Token::Type::DIVIDERS_comma: return "DIVIDERS_comma";
            case Token::Type::DIVIDERS_dot: return "DIVIDERS_dot";
            case Token::Type::DIVIDERS_left_parenthesis: return "DIVIDERS_left_parenthesis";
            case Token::Type::DIVIDERS_right_parenthesis: return "DIVIDERS_right_parenthesis";
            case Token::Type::DIVIDERS_left_square_bracket: return "DIVIDERS_left_square_bracket";
            case Token::Type::DIVIDERS_right_square_bracket: return "DIVIDERS_right_square_bracket";
            case Token::Type::DIVIDERS_left_curly_bracket: return "DIVIDERS_left_curly_bracket";
            case Token::Type::DIVIDERS_right_curly_bracket: return "DIVIDERS_right_curly_bracket";

            case Token::Type::LIT_fstring_start: return "LIT_fstring_start";
            case Token::Type::LIT_fstring_text: return "LIT_fstring_text";
            case Token::Type::LIT_fstring_interpolation_start: return "LIT_fstring_interpolation_start";
            case Token::Type::LIT_fstring_interpolation_end: return "LIT_fstring_interpolation_end";
            case Token::Type::LIT_fstring_end: return "LIT_fstring_end";

            case Token::Type::END_OF_FILE: return "END_OF_FILE";

            default: return "UNKNOWN";
        }
    }

    class Class {
    public:
        std::vector<Token::Struct> Tokenize(const std::string& source);

    private:
        std::vector<Token::Struct> tokens;
        std::size_t cursor = 0;
        Token::Position position = {};
        const std::string* currentSource = nullptr;

        [[noreturn]] void ThrowError(const std::string& message, std::size_t errorCursor) const;

        void TokenizeIdentifier(const std::string& source);
        void TokenizeNumber(const std::string& source);
        void TokenizeString(const std::string& source);
        void TokenizeOperator(const std::string& source);
        void TokenizeFString(const std::string& source);
        void TokenizeInterpolation(const std::string& source);

        void SkipWhitespace(const std::string& source);
        void SkipComment(const std::string& source);

        [[nodiscard]] char Current(const std::string& source) const;
        [[nodiscard]] char Peek(const std::string& source, std::size_t offset = 1) const;

        void Advance(const std::string& source);

        void AddToken(Token::Type type, std::string text, Token::Position start, Token::Position end);
    };
}

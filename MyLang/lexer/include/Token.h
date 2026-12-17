#pragma once
#include <string>
#include <unordered_map>

namespace Lexer::Token {
    enum class Type {
        // Keywords
        KW_module,
        KW_import,
        KW_export,
        KW_fn,
        KW_if,
        KW_else,
        KW_elif,
        KW_while,
        KW_for,
        KW_match,
        KW_return,
        KW_type,
        KW_throw,
        KW_as,

        // Modifiers
        KW_auto,
        KW_constexpr,
        KW_const,

        // Literals
        LIT_integer,
        LIT_float,
        LIT_string,
        LIT_identifier,

        // Arithmetic operators
        ARITHMETIC_plus,
        ARITHMETIC_minus,
        ARITHMETIC_multiply,
        ARITHMETIC_division,
        ARITHMETIC_integer_division,
        ARITHMETIC_power,

        // Assignment
        OP_assign,

        // Logical operators
        LOGICAL_or,
        LOGICAL_and,
        LOGICAL_not,
        LOGICAL_equal,
        LOGICAL_not_equal,
        LOGICAL_greater,
        LOGICAL_less,
        LOGICAL_greater_equal,
        LOGICAL_less_equal,

        // Other operators
        OP_arrow,
        OP_fat_arrow,

        // Delimiters
        DIVIDERS_semicolon,
        DIVIDERS_colon,
        DIVIDERS_comma,
        DIVIDERS_dot,
        DIVIDERS_left_parenthesis,
        DIVIDERS_right_parenthesis,
        DIVIDERS_left_square_bracket,
        DIVIDERS_right_square_bracket,
        DIVIDERS_left_curly_bracket,
        DIVIDERS_right_curly_bracket,

        // String interpolation
        LIT_fstring_start,
        LIT_fstring_text,
        LIT_fstring_interpolation_start,
        LIT_fstring_interpolation_end,
        LIT_fstring_end,

        // End
        END_OF_FILE
    };

    struct Position {
        int line = 0;
        int column = 0;

        void Inc() {
            column++;
        }

        void NewLine() {
            column = 0;
            line++;
        }
    };

    struct Struct {
        std::string text;
        Type type;
        Position pos;
        Position end;
    };

    static const std::unordered_map<std::string_view, Type> Keywords = {
        {"module", Token::Type::KW_module},
        {"import", Token::Type::KW_import},
        {"export", Token::Type::KW_export},

        {"fn", Token::Type::KW_fn},
        {"if", Token::Type::KW_if},
        {"else", Token::Type::KW_else},
        {"elif", Token::Type::KW_elif},
        {"while", Token::Type::KW_while},
        {"for", Token::Type::KW_for},
        {"match", Token::Type::KW_match},
        {"return", Token::Type::KW_return},
        {"type", Token::Type::KW_type},
        {"throw", Token::Type::KW_throw},
        {"as", Token::Type::KW_as},

        {"auto", Token::Type::KW_auto},
        {"constexpr", Token::Type::KW_constexpr},
        {"const", Token::Type::KW_const},
    };
}

add_library(lexer STATIC lexer.cpp include/Token.h)
target_include_directories(lexer PRIVATE "./include")
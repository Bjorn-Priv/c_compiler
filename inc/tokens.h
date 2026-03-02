#ifndef TOKENS_H  // if MY_HEADER_H is not defined
#define TOKENS_H // define it now

#include <cstring>
#include <string_view>
#include <vector>
#include <cstddef>
#include <tuple>
#include <inttypes.h>
#include <iostream>
#include <chrono>
#include <fstream>
#include <filesystem>
#include "arena.h"
#include "consts.h"

enum tokens : uint8_t {
  //single operators and punctuators
  PLUS,           // +
  MINUS,          // -
  MULTIPLY,       // *
  DIVISION,       // /
  MODULO,         // %
  EQUAL,          // =
  LESS,           // <
  GREAT,        // >
  NOT,            // !
  BIT_AND,        // &
  BIT_OR,         // |
  BIT_XOR,        // ^
  BIT_NOT,        // ~
  QUESTION,       // ?
  COLON,          // :
  DOT,            // .
  COMMA,          // ,
  SEMI_COLON,     // ;
  PAR_LEFT,       // (
  PAR_RIGHT,      // )
  STR_PAR_LEFT,   // [
  STR_PAR_RIGHT,  // ]
  CUR_PAR_LEFT,   // {
  CUR_PAR_RIGHT,  // }

  //combined operators
  PLUS_EQUAL,     // +=
  MINUS_EQUAL,    // -=
  MUL_EQUAL,      // *=
  DIV_EQUAL,      // /=
  MODULO_EQUAL,   // %=
  AND_EQUAL,      // &=
  OR_EQUAL,       // |=
  XOR_EQUAL,      // ^=
  EQUAL_EQUAL,    // ==
  NOT_EQUAL,      // !=
  LESS_EQUAL,     // <=
  GREAT_EQUAL,  // >=
  AND,            // &&
  OR,             // ||
  INCR,           // ++
  DECR,           // --
  ARROW,          // ->
  SLLI,           // <<
  SRLI,           // >>
  SLLI_EQUAL,     // <<=
  SRLI_EQUAL,     // >>=
  DOT_DOT_DOT,    // ...

  //literals
  INTEGER_LIT,
  FLOAT_LIT,
  SINGLE_CHAR_LIT,
  MULTI_CHAR_LIT,
  STRING_LIT,
  BOOL_LIT,       // true/false

  //standard keywords (C89/C99)
  AUTO, //
  BREAK, //
  CASE, //
  CHAR, //
  CONST, //
  CONTINUE, //
  DEFAULT, //
  DO, //
  DOUBLE, //
  ELSE, //
  ENUM, //
  EXTERN, //
  FLOAT, //
  FOR, //
  GOTO, //
  IF, //
  INLINE, //
  INT, //
  REGISTER, //
  RESTRICT, //
  RETURN, //
  SIZEOF, //
  STATIC, //
  STRUCT, //
  SWITCH, //
  TYPEDEF, //
  UNION, //
  VOLATILE, //
  VOID, //
  WHILE, //

  //C11 keywords
  ATOMIC, //        // _Atomic
  GENERIC, //       // _Generic
  ALIGNAS, //

  //C23 keywords / literals
  ALIGNOF,//        // alignof
  BOOL, //          //_Bool
  CONSTEXPR,      // constexpr
  NULLPTR, //       // nullptr
  TYPEOF, //        // typeof
  TYPEOF_UNQUAL,//  // typeof_unqual
  LONG, //
  SHORT, //
  SIGNED, //
  UNSIGNED, //

  //identifiers and errors
  IDENTIFIER,
  HASH,
  ERROR,
  COMMENT,

  //preprocessor
  PPDEFINE,
  PPUNDEF,
  PPINCLUDE,
  PPIF,
  PPIFDEF,
  PPIFNDEF,
  PPELIF,
  PPELSE,
  PPENDIF,
  PPLINE,
  PPERROR,
  PPPRAGMA,
  PP_PRAGMA
};


class Token {
  private:
    tokens token;
    std::string_view lexeme;
    size_t lineNum;
  public:
    Token(tokens t, std::string_view l, size_t line) : token(t), lexeme(l), lineNum(line){};

    Token() noexcept = default;

    Token(const Token& o) noexcept = default;

    Token(Token&& o) noexcept = default;

    inline Token& operator=(const Token& o) noexcept = default;

    inline Token& operator=(Token&& o) noexcept = default;

    inline tokens getToken() noexcept {return token;}; 

    inline std::string_view getLexeme() noexcept {return lexeme;};

    inline size_t getLineNum() noexcept {return lineNum;};

    ~Token() = default;
};


#endif
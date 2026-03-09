#include "../inc/lexer.h"
#include <iostream>

//helper function to lex number literals
Token Lexer::LexNumberLiteral() noexcept {
  Input* in = inputs.back();
  const char* lexeme = in->ptr;
  bool isFloat = false;
  //digits
  while (LexDig(*in->ptr)) in->ptr++; //while

  //decimal point
  if (*in->ptr == '.') {
    isFloat = true;
    in->ptr++;
    while (LexDig(*in->ptr)) in->ptr++; //while
  }

  //scientific notation
  if (*in->ptr == 'e' || *in->ptr == 'E') {
    isFloat = true;
    in->ptr++;
    if (*in->ptr == '+' || *in->ptr == '-') in->ptr++;
    if (!LexDig(*in->ptr)) return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
    while (LexDig(*in->ptr)) in->ptr++; //while
  }
  //suffix checking
  if (isFloat && (in->ptr[0] == 'f' || in->ptr[0] == 'F' || in->ptr[0] == 'l' || in->ptr[0] == 'L')) in->ptr++;
  else if (!isFloat) { //suffix for integers
    const char* suffix = in->ptr;
    while (LexIdRest(*suffix) && (suffix-in->ptr) < 3) suffix++;
    switch (suffix-in->ptr) {
      case 1:
        if (LexSuf1(*in->ptr)) in->ptr++;
        break;

      case 2:
        if (LexSuf2(loadHW(in->ptr))) in->ptr+=2;
        break;

      case 3:
        if (LexSuf3(loadHW(in->ptr), in->ptr[2])) in->ptr+=3;
        break;
    
      default:
        break;
    } //switch
  }
  if (LexIdRest(*in->ptr)) {
    do {
      in->ptr++;
    } while (LexIdRest(*in->ptr)); //while
    return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
  }
  return {isFloat ? FLOAT_LIT : INTEGER_LIT, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
} //LexNumberLiteral

//helper function to lex char literal
Token Lexer::LexCharLiteral() noexcept {
  Input* in = inputs.back();
  const char* lexeme = in->ptr;
  lexeme++;
  in->ptr++;
  bool fault{false};

  if (*in->ptr == '\\') { //escape sequence
    in->ptr++;
    fault = LexCharEscape(in->ptr);

  } else if (*lexeme == '\'') { //empty char
    in->ptr++;
    return {ERROR, "", getPhysicalLine(lexeme-in->base)};

  } else if (*in->ptr == '\n') { //enter after opening '
    in->ptr++;
    in->logLines++;
    in->atLinesStart = true;
    return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)-1}), getPhysicalLine(lexeme-in->base)};

  } else if (!in->ptr) //end of file before ending '
    return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};

  in->ptr++;
  if (*in->ptr != '\'') { //multi character
    do { //lex rest of char literal
      if (*in->ptr == '\\') {
        in->ptr++;
        fault = (LexCharEscape(in->ptr) || fault);

      } else if (*in->ptr == '\n') { //end line
        in->ptr++;
        in->logLines++;
        in->atLinesStart = true;
        return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)-1}), getPhysicalLine(lexeme-in->base)};

      } else if (!in->ptr) //end of file
        return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
      in->ptr++;
    } while (*in->ptr != '\''); //while
    in->ptr++;
    return {(fault ? ERROR : MULTI_CHAR_LIT), identifiers.add({lexeme, size_t(in->ptr-lexeme)-1}), getPhysicalLine(lexeme-in->base)};
  } 
  return {SINGLE_CHAR_LIT, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
} //LexCharLiteral

//helper function to lex string literals
Token Lexer::LexStrLiteral() noexcept {
  Input* in = inputs.back();
  const char* lexeme = in->ptr;
  lexeme++;
  bool fault{false};
  do {
    in->ptr++;
    if (*in->ptr == '\\'){
      in->ptr++;
      fault = (LexCharEscape(in->ptr) || fault);

    } else if (*in->ptr == '\n') {
        in->ptr++;
        in->logLines++;
        in->atLinesStart = true;
        return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)-1}), getPhysicalLine(lexeme-in->base)};

    } else if (!in->ptr) {
      return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
    }
  } while (*in->ptr != '\"'); //while

  in->ptr++;
  return {(fault ? ERROR : STRING_LIT), identifiers.add({lexeme, size_t(in->ptr-lexeme)-1}), getPhysicalLine(lexeme-in->base)};
} //LexStrLiteral

//helperfunction to lex identifiers
Token Lexer::LexIdentLiteral() noexcept {
  if (inputs.empty()) {
    // std::cerr << "ITS GOING WRONGHERE EMPTY INPUTS _-___-______------------------------\n";
  }
  Input* in = inputs.back();
  const char* lexeme= in->ptr;
  //  std::cerr << "LOOPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP-\n";
  do {
    if (*in->ptr == '\\'){
      //  std::cerr << "ESCAPE--------------------------------------------------------\n";
      do {
        in->ptr++;
        if (!LexLegalUCN(in->ptr)) {
          while (LexIdRest(*in->ptr)) in->ptr++;
          return {ERROR, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
        }
      } while (*in->ptr == '\\'); //while
      
    } else 
      in->ptr++;
  } while (LexIdRest(*in->ptr)); //while
  //  std::cerr << "IRETURNING_------------------------\n";
  return {LexMatchKey(lexeme, (size_t(in->ptr-lexeme))), identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};
} //LexIdentLiteral

// C lexer
Token Lexer::LexerC() {
  Input* in = inputs.back();
  const char* lexeme = in->ptr;

  if (LexWhite(*in->ptr)) {
    // std::cerr << "LEXWHITE _-___-______------------------------\n";

    do {
      //std::cerr << "BEGIN WHILE _-___-______------------------------\n";

      if (*in->ptr == '\n') {
        // std::cerr << "IIN IFS _-___-______------------------------\n";

        if (!in->atLinesStart) in->atLinesStart = true;
        in->logLines++;
        // std::cerr << "OUT OF IF _-___-______------------------------\n";
      } 
      //std::cerr << "COMPARE1  --" << int(*in->ptr) << "\n";
      in->ptr++;
      //std::cerr << "COMPARE2  --" << int(*in->ptr) << "\n";
      if (*in->ptr == '\0') break;
    } while (LexWhite(*in->ptr)); //while
    // std::cerr << "returngin from white _-___-______------------------------\n";

    return {COMMENT, "", getPhysicalLine(lexeme-in->base)};
  }

  if (LexIdStart(*in->ptr) || *in->ptr == '\\') { //identifier or keyword with unicode escapes
    //std::cerr << "IDSTART _-___-______------------------------\n";

    in->atLinesStart = false;
    return LexIdentLiteral();

  } else if (LexDig(*in->ptr) || (*in->ptr == '.' && LexDig(in->ptr[1]))) { //integer or float
    //std::cerr << "DIGIT _-___-______------------------------\n";

    in->atLinesStart = false;
    return LexNumberLiteral();

  } else if (*in->ptr == '\"') { //string literal
    //std::cerr << "STRING LOTERALPUTS _-___-______------------------------\n";
    in->atLinesStart = false;
    return LexStrLiteral();

  } else if (*in->ptr == '\'') { //char literal
    //std::cerr << "ICHAR ITERALUTS _-___-______------------------------\n";

    in->atLinesStart = false;
    return LexCharLiteral();

  } else {
    //std::cerr << "IREST SWITCHTS _-___-______------------------------\n";

    switch (*in->ptr) {
    case '=':
      in->atLinesStart = false;
      if (in->ptr[1] == '=') {in->ptr+=2; return {EQUAL_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {EQUAL, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '+':
      in->atLinesStart = false;
      if (in->ptr[1] == '+') {in->ptr+=2; return {INCR, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == '=') {in->ptr+=2; return {PLUS_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {PLUS, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;
    
    case '-':
      in->atLinesStart = false;
      if (in->ptr[1] == '>') {in->ptr+=2; return {ARROW, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == '-') {in->ptr+=2; return {DECR, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == '=') {in->ptr+=2; return {MINUS_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {MINUS, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '*':
      in->atLinesStart = false;
      if (in->ptr[1] == '=') {in->ptr+=2; return {MUL_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {MULTIPLY, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '/':
      if (in->ptr[1] == '/') { //single line comment
        in->ptr+=2; 
        while (*in->ptr != '\n' && *in->ptr != '\0') 
          in->ptr++; 
        return {COMMENT, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};} 
      else if (in->ptr[1] == '*') { //multi-line comment
        in->ptr+=2; 
        while (!(in->ptr[0] == '*' && in->ptr[1] == '/') && *in->ptr != '\0') {
          if (*in->ptr == '\n') {in->logLines++; in->atLinesStart = true;}
          in->ptr++; 
        }
        if (*in->ptr != '\0') 
          in->ptr+=2; 
        return {COMMENT, identifiers.add({lexeme, size_t(in->ptr-lexeme)}), getPhysicalLine(lexeme-in->base)};} 
      else if (in->ptr[1] == '=') {in->ptr+=2; in->atLinesStart = false; return {DIV_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; in->atLinesStart = false; return {DIVISION, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;
    
    case '%':
      in->atLinesStart = false;
      if (in->ptr[1] == '=') {in->ptr+=2; return {MODULO_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == '>') {in->ptr+=2; return {CUR_PAR_RIGHT, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {MODULO, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;
    
    case '<':
      in->atLinesStart = false;
      if (in->ptr[1] == '<') {
        if (in->ptr[2] == '=') {in->ptr+=3; return {SLLI_EQUAL, identifiers.add({lexeme, 3}), getPhysicalLine(lexeme-in->base)};}
        else {in->ptr+=2; return {SLLI, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}} 
      else if (in->ptr[1] == '=') {in->ptr+=2; return {LESS_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == ':') {in->ptr+=2; return {STR_PAR_LEFT, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == '%') {in->ptr+=2; return {CUR_PAR_LEFT, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {LESS, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;
    
    case '>':
      in->atLinesStart = false;
      if (in->ptr[1] == '>') {
        if (in->ptr[2] == '=') {in->ptr+=3; return {SRLI_EQUAL, identifiers.add({lexeme, 3}), getPhysicalLine(lexeme-in->base)};}
        else {in->ptr+=2; return {SRLI, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      } else if (in->ptr[1] == '=') {in->ptr+=2; return {GREAT_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {GREAT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '!':
      in->atLinesStart = false;
      if (in->ptr[1] == '=') {in->ptr+=2; return {NOT_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {NOT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '&':
      in->atLinesStart = false;
      if (in->ptr[1] == '&') {in->ptr+=2; return {AND, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == '=') {in->ptr+=2; return {AND_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {BIT_AND, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '|':
      in->atLinesStart = false;
      if (in->ptr[1] == '|') {in->ptr+=2; return {OR, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else if (in->ptr[1] == '=') {in->ptr+=2; return {OR_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {BIT_OR, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '^':
      in->atLinesStart = false;
      if (in->ptr[1] == '=') {in->ptr+=2; return {XOR_EQUAL, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {BIT_XOR, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case '~': 
      in->atLinesStart = false; in->ptr++; return {BIT_NOT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;
    
    case '?': 
      in->atLinesStart = false; in->ptr++; return {QUESTION, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;

    case ':': 
      if (in->ptr[1] == '>') {in->ptr+=2; return {STR_PAR_RIGHT, identifiers.add({lexeme, 2}), getPhysicalLine(lexeme-in->base)};}
      else {in->atLinesStart = false; in->ptr++; return {COLON, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;
    
    case '.': 
      in->atLinesStart = false;
      if (in->ptr[1] == '.' && in->ptr[2] == '.') {in->ptr+=3; return {DOT_DOT_DOT, identifiers.add({lexeme, 3}), getPhysicalLine(lexeme-in->base)};}
      else {in->ptr++; return {DOT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};}
      break;

    case ',': 
      in->atLinesStart = false; in->ptr++; return {COMMA, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};
      break;

    case ';': 
      in->atLinesStart = false; in->ptr++; return {SEMI_COLON, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;

    case '(': 
      in->atLinesStart = false; in->ptr++; return {PAR_LEFT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;

    case ')': 
      in->atLinesStart = false; in->ptr++; return {PAR_RIGHT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;
    
    case '[': 
      in->atLinesStart = false; in->ptr++; return {STR_PAR_LEFT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;

    case ']': 
      in->atLinesStart = false; in->ptr++; return {STR_PAR_RIGHT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;

    case '{': 
      in->atLinesStart = false; in->ptr++; return {CUR_PAR_LEFT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;
    
    case '}': 
      in->atLinesStart = false; in->ptr++; return {CUR_PAR_RIGHT, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)}; 
      break;

    default: 
      in->atLinesStart = false; in->ptr++; return {ERROR, identifiers.add({lexeme, 1}), getPhysicalLine(lexeme-in->base)};
      break;
    } //switch 
  }
} //LexerC

//main loop
Lexer::Lexer(std::string& filename, const std::vector<std::filesystem::path>& nwdirs, stringArena& o) : inputs(), tokenlist(), identifiers(o), dirs(nwdirs), macros(), states() {
  Token tok;
  addFile(filename);
  Input* in{};
  // std::cerr << "starting\n";
  while (!inputs.empty()) {
    //PP directive

    in = inputs.back();

    if ((*in->ptr == '#' || (*in->ptr == '%' && in->ptr[1] == ':')) && in->atLinesStart) {
      std::cerr << "hash found\n";
      if (*in->ptr == '%') in->ptr += 2;
      else in->ptr++; 
      LexerPP();
      continue;
    }
    tok = LexerC();

    if ((states.empty() || states.back()->thisActive) && tok.getToken() != COMMENT /*&& tok.getLexeme().size() != 0*/) {//no comments UNCOMMENT statement to include comments
      //std::cerr << int(tok.getToken()) << " - " << tok.getLexeme() << " - " << tok.getLineNum() << "\n";
      tokenlist.push_back(tok); //push token
    }
    //std::cerr<< "here\n";
    if (*in->ptr == '\0') {
      inputs.pop_back(); 
    }
  } //while
} //Lexer
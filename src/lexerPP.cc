#include "../inc/lexer.h"
#include <iostream>

void Lexer::HandleInclude(Input& in){
  const char* lexeme = in.ptr;
  std::cerr << "include handled\n";
  if (*in.ptr == '<') {
    in.ptr++;
    lexeme = in.ptr;
    while (*in.ptr != '>') {
      if (!in.ptr || *in.ptr == '\n') {
        std::cerr << "No closing '>' for #include\nLine"
                  << getPhysicalLine(lexeme-in.base)
                  << "\n\n";
      } 
      in.ptr++;
    } //while
    appendSTDHeader({lexeme, size_t(in.ptr-lexeme)});
    in.ptr++;

  } else if (*in.ptr == '\"') {
    in.ptr++;
    lexeme = in.ptr;
    while (*in.ptr != '\"') {
      if (!in.ptr || *in.ptr == '\n') {
        std::cerr << "No closing '\"' for #include\nLine"
                  << getPhysicalLine(lexeme-in.base)
                  << "\n\n";
      } 
      in.ptr++;
    } //while
    appendCUSHeader({lexeme, size_t(in.ptr-lexeme)});
    in.ptr++;

  } else {
    lexeme = in.ptr;
    while (*in.ptr != '\n' && *in.ptr != '\0') in.ptr++; //while

    std::string header = {lexeme, size_t(in.ptr-lexeme)};
    std::cerr << "Invalid include file name: " << header
              << "\nLine: " 
              <<  getPhysicalLine(lexeme-in.base)
              << "\n\n";
    if (*in.ptr == '\n') {
      in.logLines++;
      in.ptr++;
    }
  }
} //HandleInclude

//helper function to handle define directives
void Lexer::HandleDefine(Input& in) {
  const char* lexeme = in.ptr;
  while(LexWhite(*in.ptr)) {
    if (*in.ptr == '\n') {
      std::cerr << "No identifier after #define\nLine: "
                << getPhysicalLine(lexeme-in.base)
                << "\n\n";
      in.logLines++;
      in.ptr++;
      return; /*error*/
    }
    in.ptr++;
  } //while

  if (!LexIdStart(*in.ptr)) {
    lexeme = in.ptr;
    while (*in.ptr && *in.ptr != '\n') in.ptr++;
    std::cerr << "Invalid identifier after #define\nLine: "
              << getPhysicalLine(lexeme-in.base)
              << "\n\n";
    if (*in.ptr == '\n') {
      in.logLines++;
      in.ptr++;
    }
    return;
  } 

  do {
    in.ptr++;
  } while (LexIdRest(*in.ptr)); //while

  std::string_view name = identifiers.add({lexeme, size_t(in.ptr-lexeme)});
  bool function = (*in.ptr == '(');
  std::vector<std::string_view> params;

  lexeme = in.ptr;
  if (function) { //function macro
    in.ptr++;
    
    while (LexWhite(*in.ptr)) {
      if (*in.ptr == '\n') {
        std::cerr << "No closing Parentheses after function macro #define\nLine: "
                  << getPhysicalLine(lexeme-in.base)
                  << "\n\n";
        return; /*error*/
      }
      in.ptr++;
    } //while

    if (*in.ptr != ')')
      while (true) {
        while (LexWhite(*in.ptr)) {
          if (*in.ptr == '\n') {
            std::cerr << "No closing Parentheses after function macro #define\nLine: "
                      << getPhysicalLine(lexeme-in.base)
                      << "\n\n";
            return; /*error*/
          }
          in.ptr++;
        } //while

        if (!LexIdStart(*in.ptr)) {
          lexeme = in.ptr;
          while (*in.ptr && *in.ptr != '\n') in.ptr++;
          std::cerr << "Invalid identifier for argument in function macro #define\nLine: "
                    << getPhysicalLine(lexeme-in.base)
                    << "\n\n";
          return;
        }
        
        do {
          in.ptr++;
        } while (LexIdRest(*in.ptr)); //while
        //add new parameter
        params.emplace_back(identifiers.add({lexeme, size_t(in.ptr-lexeme)}));

        while (LexWhite(*in.ptr)) {
          if (*in.ptr == '\n') {
            std::cerr << "No closing Parentheses after function macro #define\nLine: "
                      << getPhysicalLine(lexeme-in.base)
                      << "\n\n";
            return; /*error*/
          }
          in.ptr++;
        } //while

        if (*in.ptr == ',') {
          in.ptr++;
          continue;
        }
        if (*in.ptr == ')') {
          in.ptr++;
          break;
        }
        while (*in.ptr && *in.ptr != '\n') in.ptr++; //while
        
        std::cerr << "Invalid argument definition after function macro #define\nLine: "
                  << getPhysicalLine(lexeme-in.base)
                  << "\n\n";
        return;/*error*/
      } //while

    macros[name] = Macros{true, std::move(params), LexReplace(in)};
  } else { //normal macro
    macros[name] = Macros{false, {}, LexReplace(in)};
  }
} //HandleDefine

//helper function to Handle Undefine directive
void Lexer::HandleUndefine(Input& in) {
  const char* lexeme = in.ptr;
  while(LexWhite(*in.ptr)) {
    if (*in.ptr == '\n') {
      std::cerr << "No identifier after macro #undef\nLine: "
                << getPhysicalLine(lexeme-in.base)
                << "\n\n";
      return; /*error*/
    }
    in.ptr++;
  } //while

  if (!LexIdStart(*in.ptr)) {
    lexeme = in.ptr;
    while (*in.ptr && *in.ptr != '\n') in.ptr++;
    std::cerr << "Invalid identifier for macro #undef\nLine: "
              << getPhysicalLine(lexeme-in.base)
              << "\n\n";
    return;
  } 

  lexeme = in.ptr;
  do {
    in.ptr++;
  } while (LexIdRest(*in.ptr)); //while
  std::string_view name = identifiers.add({lexeme, size_t(in.ptr-lexeme)});
  
  if (macros.erase(name) == 0) {
    std::cerr << "Non-existent identifier to undefine for #undef\nLine: "
              << getPhysicalLine(lexeme-in.base)
              << "\n\n";
    return; 
  }
} //HandleUndefine

//helper function for Ifdef directive
void Lexer::HandleIfdef(Input& in) {
  const char* lexeme = in.ptr;
  while(LexWhite(*in.ptr)) {
    if (*in.ptr == '\n') {
      std::cerr << "No identifier for macro #ifdef\nLine: "
                << getPhysicalLine(lexeme-in.base)
                << "\n\n";
      return; /*error*/
    }
    in.ptr++;
  }

  if (!LexIdStart(*in.ptr)) {
    lexeme = in.ptr;
    while (*in.ptr && *in.ptr != '\n') in.ptr++;
    std::cerr << "Invalid identifier for macro #ifdef\nLine: "
              << getPhysicalLine(lexeme-in.base)
              << "\n\n";
    return;
  } 

  lexeme = in.ptr;
  do {
    in.ptr++;
  } while (LexIdRest(*in.ptr)); //while

  std::string_view name = identifiers.add({lexeme, size_t(in.ptr-lexeme)});
  bool contains = (macros.find(name) != macros.end());
  bool parent = states.empty() ? true : states.back().thisActive;
  bool cond = parent && contains;

  states.push_back({parent, cond, cond});
} //HandleIfdef

//helper function to handle ifndef directive
void Lexer::HandleIfndef(Input& in) {
  const char* lexeme = in.ptr;
  while(LexWhite(*in.ptr)) {
    if (*in.ptr == '\n') {
      std::cerr << "No identifier for macro #ifndef\nLine: "
                << getPhysicalLine(lexeme-in.base)
                << "\n\n";
      return; /*error*/
    }
    in.ptr++;
  } //while

  if (!LexIdStart(*in.ptr)) {
    lexeme = in.ptr;
    while (*in.ptr && *in.ptr != '\n') in.ptr++;
    std::cerr << "Invalid identifier for macro #ifndef\nLine: "
              << getPhysicalLine(lexeme-in.base)
              << "\n\n";
    return;
  } 

  lexeme = in.ptr;
  do {
    in.ptr++;
  } while (LexIdRest(*in.ptr)); //while

  std::string_view name = identifiers.add({lexeme, size_t(in.ptr-lexeme)});
  bool contains = (macros.find(name) == macros.end());
  bool parent = states.empty() ? true : states.back().thisActive;
  bool cond = parent && contains;

  states.push_back({parent, cond, cond});
} //HandleIfndef

//helper function to lex identifers for PP lexer
Token Lexer::LexIdentLiteralPP() noexcept {
  Input& in = inputs.back();
  const char* lexeme = in.ptr;
  do {
    if (*in.ptr == '\\'){
      do {
        in.ptr++;
        if (!LexLegalUCN(in.ptr)) {
          while (LexIdRest(*in.ptr)) in.ptr++; //while
          return {ERROR, identifiers.add({lexeme, size_t(in.ptr-lexeme)}), getPhysicalLine(lexeme-in.base)};
        }
      } while (*in.ptr == '\\'); //while
      
    } else 
      in.ptr++;
  } while (LexIdRest(*in.ptr)); //while
  return {LexMatchKeyPP(lexeme, (size_t(in.ptr-lexeme))), identifiers.add({lexeme, size_t(in.ptr-lexeme)}), getPhysicalLine(lexeme-in.base)};
} //LexIdentLiteralPP

void Lexer::LexerPP() {
  Input& in = inputs.back();
  std::cerr << "in pp lexer\n";
  while(LexWhite(*in.ptr)) {
    in.ptr++;
  } //while

  Token tok = LexIdentLiteralPP();

  while(LexWhite(*in.ptr)) {
    in.ptr++;
  } //while

  const char* lexeme = in.ptr;
  switch (tok.getToken()) {
  case PPINCLUDE:
    if (!states.empty() && !states.back().thisActive) {
      skipLine(in);
      return;
    }
    HandleInclude(in);
    break;

  case PPDEFINE:{
    if (!states.empty() && !states.back().thisActive) {
      skipLine(in);
      return;
    }
    HandleDefine(in);
    break;}

  case PPUNDEF:{
    if (!states.empty() && !states.back().thisActive) {
      skipLine(in);
      return;
    }
    HandleUndefine(in);
    break;}

  case PPIF:{
    std::vector<Token> expr = LexReplace(in);

    bool parent = states.empty() ? true : states.back().thisActive;
    bool cond = parent && EvalPPIfExp(expr);

    states.push_back({parent, cond, cond});
    break;}

  case PPIFDEF:{
    HandleIfdef(in);
    break;}

  case PPIFNDEF:{
    HandleIfndef(in);
    break;}

  case PPELIF:{
    if (states.empty()) {
      while (*in.ptr && *in.ptr != '\n') in.ptr++;
      std::cerr << "Unmatched #elif\nLine: "
                << getPhysicalLine(lexeme-in.base)
                << "\n\n";
      if (*in.ptr == '\n') {
        in.logLines++;
        in.ptr++;
      }
      return;
    }

    Ifstate& s = states.back();

    if (!s.parentActive || s.branchTaken) {
      s.thisActive = false;
    } else {
      std::vector<Token> expr = LexReplace(in);
      bool cond = EvalPPIfExp(expr);
      s.thisActive = cond;
      s.branchTaken |= cond;
    }
    break;}

  case PPELSE:{
    if (states.empty()) {
      while (*in.ptr && *in.ptr != '\n') in.ptr++;
      std::cerr << "Unmatched #else\nLine: "
                << getPhysicalLine(lexeme-in.base)
                << "\n\n";
      if (*in.ptr == '\n') {
        in.logLines++;
        in.ptr++;
      }
      return;
    }

    Ifstate& s = states.back();

    if (!s.parentActive || s.branchTaken) {
      s.thisActive = false;
    } else {
      s.thisActive = true;
      s.branchTaken = true;
    }
    break;}

  case PPENDIF:
    if (states.empty()) {
      while (*in.ptr && *in.ptr != '\n') in.ptr++;
      std::cerr << "Unmatched #endif\nLine: "
                << getPhysicalLine(lexeme-in.base)
                << "\n\n";
      if (*in.ptr == '\n') {
        in.logLines++;
        in.ptr++;
      }
      return;
    }
    states.pop_back();
    break;

  case PPLINE:
    /*dont know yet*/
    break;

  case PPERROR:
    /*dont know yet*/
    break;

  case PPPRAGMA:
    //define header if not defined or smthn
    break;

  case PP_PRAGMA:
    //same as pragma or smthn
    break;
  
  default:
    break;
  }
  std::cerr << "after switch\n";
  if (!states.empty() && !states.back().thisActive) {
    skipInactive(in);
    return;
  }
  std::cerr << "after switch2 with: " << &in.ptr << "\n";
  std::cerr << "back being: " << &states.back() << "\n";
  while (LexWhite(in.ptr[0])) {
    if (in.ptr[0] == '\n') {
      std::cerr << "in the if\n";
      in.logLines++;
      in.ptr++;
      return;
    } 
    in.ptr++;
  } //while
  std::cerr << "after switch3\n";

  if (in.ptr[0] != '\0') {
    std::cerr << "in the if\n";
    lexeme = in.ptr;
    while (in.ptr && in.ptr[0] != '\n') in.ptr++;
    std::cerr << "unknown extra arguments for #****\nLine: "
              << getPhysicalLine(lexeme-in.base)
              << "\n\n";
    if (in.ptr[0] == '\n') {
      in.logLines++;
      in.ptr++;
    }

    std::cerr << "before return in if\n";
    return; /*error, consume untill endline*/
  } else {
    return;
  }
}
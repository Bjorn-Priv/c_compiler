#if !defined(_WIN32) && (!defined(__BYTE_ORDER__) || __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__)
  #error "This code requires a little-endian target."
#endif

#ifndef LEXER_H // if MY_HEADER_H is not defined
#define LEXER_H // define it now

#include "tokens.h"

//keyword matching for PP lexer
inline tokens LexMatchKeyPP(const char* o, size_t len) noexcept {
  switch (len) {
    case 2:
      if (o[0] == 'i' && o[1] == 'f') return PPIF;
      break;

    case 4:
      switch (loadW(o)) {
        case _ELSE: return PPELSE; break; 
        case _ELIF: return PPELIF; break;
        case _LINE: return PPLINE; break;
        default: break;}
      break;

    case 5:
      switch (loadW(o)) {
        case _ENDI: if (o[4] == 'f') return PPENDIF; break;
        case _UNDE: if (o[4] == 'f') return PPUNDEF; break;
        case _ERRO: if (o[4] == 'r') return PPERROR; break;
        case _IFDE: if (o[4] == 'f') return PPIFDEF; break;
        default: break;}
      break;

    case 6:
      switch (loadW(o)) {
        case _IFND: if (loadHW(o+4) == _EF) return PPIFNDEF; break;
        case _DEFI: if (loadHW(o+4) == _NE) return PPDEFINE; break;
        case _PRAG: if (loadHW(o+4) == _MA) return PPPRAGMA; break;
        default: break;}
      break;

    case 7:
      switch (loadW(o)) {
        case _INCL: if (loadHW(o+4) == _UD && o[6] == 'e') return PPINCLUDE; break;
        case __PRA: if (loadHW(o+4) == _GM && o[6] == 'a') return PP_PRAGMA; break;
        default: break;}
      break;
    
    default:
      break;
  }
  return IDENTIFIER;
} //LexMatchKeyPP

//keyword matching for normal lexer
inline tokens LexMatchKey(const char* o, size_t len) noexcept {
  switch (len) {
  case 2:{
    uint16_t pre = loadHW(o);
    if (pre == _IF) return IF;
    else if (pre == _DO) return DO;
    break;}

  case 3:{
    uint16_t pre = loadHW(o);
    if (pre == _IN) 
      {if (o[2] == 't') return INT;}

    else if (pre == _FO && o[2] == 'r') return FOR;
    break;}

  case 4:{
    switch (loadW(o)) {
      case _VOID: return VOID;
      case _CHAR: return CHAR;
      case _LONG: return LONG;
      case _AUTO: return AUTO;
      case _ELSE: return ELSE;
      case _CASE: return CASE;
      case _ENUM: return ENUM;
      case _GOTO: return GOTO;
      default: break;}
    break;}

  case 5:{
    uint32_t pre = loadW(o);
    if (pre == _CONS) 
      {if (o[4] == 't') return CONST;}

    else if (pre == _WHIL) 
      {if (o[4] == 'e') return WHILE;}

    else if (pre == _BREA) 
      {if (o[4] == 'k') return BREAK;}

    else if (pre == _FLOA) 
      {if (o[4] == 't') return FLOAT;}
    
    else if (pre == _SHOR) 
      {if (o[4] == 't') return SHORT;}

    else if (pre == _UNIO) 
      {if (o[4] == 'n') return UNION;}
  
    else if (pre == __BOO && o[4] == 'l') return BOOL;
    break;}

  case 6:{
    uint32_t pre = loadW(o);
    uint16_t suf = loadHW(o+4);
    if (pre == _STAT) 
      {if (suf == _IC) return STATIC;}
    
    else if (pre == _RETU) 
      {if (suf == _RN) return RETURN;}

    else if (pre == _SIGN) 
      {if (suf == _ED) return SIGNED;}

    else if (pre == _SIZE) 
      {if (suf == _OF) return SIZEOF;}

    else if (pre == _STRU) 
      {if (suf == _CT) return STRUCT;}

    else if (pre == _INLI)  
      {if (suf == _NE) return INLINE;}

    else if (pre == _SWIT) 
      {if (suf == _CH) return SWITCH;}

    else if (pre == _DOUB) 
      {if (suf == _LE) return DOUBLE;}

    else if (pre == _TYPE) 
      {if (suf == _OF) return TYPEOF;}

    else if (pre== _EXTE && suf == _RN) return EXTERN;
    break;}

  case 7:{
    uint32_t pre = loadW(o);
    uint16_t suf = loadHW(o+4);
    if (pre == _TYPE) 
      {if (suf == _DE && o[6] == 'f') return TYPEDEF;}

    else if (pre == _DEFA) 
      {if (suf == _UL && o[6] == 't') return DEFAULT;}

    else if (pre == __ATO) 
      {if (suf == _MI && o[6] == 'c') return ATOMIC;}

    else if (pre == _ALIG) {
      if (suf == _NO) 
        {if (o[6] == 'f') return ALIGNOF;}

      else if (suf == _NA && o[6] == 's') return ALIGNAS;
    }
    else if (pre == _NULL && suf == _PT && o[6] == 'r') return NULLPTR;
    break;}
  
  case 8:{
    switch (loadDW(o)) {
      case _UNSIGNED: return UNSIGNED;
      case _VOLATILE: return VOLATILE;
      case _REGISTER: return REGISTER;
      case _RESTRICT: return RESTRICT;
      case _CONTINUE: return CONTINUE;
      case __GENERIC: return GENERIC;
      default: break;}
    break;}

  case 13:{
    if (loadDW(o) == _TYPEOF_U && loadW(o+8) == _NQUA && o[12] == 'l') return TYPEOF_UNQUAL;
    break;}

  default:
    break;
  }
  return IDENTIFIER;
} //LexMatchKey


class Lexer {
  public:
    //default constructor
    Lexer(stringArena& nwidentifiers) : inputs(), tokenlist(), identifiers(nwidentifiers), dirs(), macros(), states() {};

    Lexer(std::string&, const std::vector<std::filesystem::path>&, stringArena&);

    //no copy constructors
    Lexer(const Lexer& o) = delete;
    Lexer& operator=(Lexer&) = delete;
    //no equal sign move
    inline Lexer& operator=(Lexer&& o) = delete;

    //move constructor
    inline Lexer(Lexer&& o) noexcept = default;

    //getter for token queue
    inline const std::vector<Token>& getTokens() noexcept {return tokenlist;};

    ~Lexer() = default;

  private:
    struct Input { //input buffers
      std::vector<char> buffer{};
      std::vector<size_t> physLines{};

      const char* base{nullptr};
      const char* ptr{nullptr};

      size_t currIndex{0};
      size_t logLines{0};
      bool atLinesStart{true};

      std::string filePath{""};

      Input() = default;

      ~Input() = default;
  
      Input(const Input& other) : buffer(other.buffer), physLines(other.physLines), base(other.base),
                                  ptr(other.ptr), currIndex(other.currIndex), logLines(other.logLines),
                                  atLinesStart(other.atLinesStart), filePath(other.filePath) {};
  
      Input& operator=(const Input& other) {
        this->buffer = other.buffer;
        this->physLines = other.physLines;
        this->base = other.base;
        this->ptr = other.ptr;
        this->currIndex = other.currIndex;
        this->logLines= other.logLines;
        this->atLinesStart = other.atLinesStart;
        this->filePath = other.filePath;
        return *this;
      }
    };

    struct Macros { //macro logic
      bool function;
      std::vector<std::string_view> params;
      std::vector<Token> replacement;
    };

    struct Ifstate { //Ifstate logic
      bool parentActive; //is the enclosing IF active?
      bool thisActive; //is this branch active?
      bool branchTaken; //has a branch in this chain been taken?

      Ifstate() = default;

      Ifstate(bool nparentActive, bool nthisActive, bool nbranchTaken) : parentActive(nparentActive), 
                                      thisActive(nthisActive), 
                                      branchTaken(nbranchTaken) {};

      ~Ifstate() = default;
  
      Ifstate(const Ifstate& other) : parentActive(other.parentActive), 
                                      thisActive(other.thisActive), 
                                      branchTaken(other.branchTaken) {};
  
      Ifstate& operator=(const Ifstate& other) {
        this->parentActive = other.parentActive;
        this->thisActive = other.thisActive;
        this->branchTaken = other.branchTaken;
        return *this;
      }
    };

    std::vector<Input*> inputs;
    std::vector<Token> tokenlist;
    stringArena& identifiers;
    std::vector<std::filesystem::path> dirs;
    std::unordered_map<std::string_view, Macros> macros;
    std::vector<Ifstate*> states;

    //normal lexer
    Token LexerC();

    //PP lexer for macros and directives
    void LexerPP();

    /*-------------------------- functions used by LexerC --------------------------------------*/
    //helperfunctions
    Token LexNumberLiteral() noexcept;
    Token LexCharLiteral() noexcept;
    Token LexStrLiteral() noexcept;
    Token LexIdentLiteral() noexcept;

    //checks if it is a valid Unicode escape
    //returns true upon valid escape
    //false upon invalid escape
    inline bool LexLegalUCN(const char*& Ptr) noexcept {
      if (*Ptr == 'U') { //8 Hex digits
        Ptr++;
        for (int i = 0; i < 8; i++) { 
          if (!LexHex(*Ptr)) return false;
          Ptr++;
        } //for
        return true;

      } else if (*Ptr == 'u') { //4 Hex digits
        Ptr++;
        for (int i = 0; i < 4; i++) { 
          if (!LexHex(*Ptr)) return false;
          Ptr++;
        } //for
        return true;
      } 
      return false;
    } //LexLegalUCN

    //checks if there is a valid escape sequence
    //returns true upon invalid escape
    //false upon valid escape
    inline bool LexCharEscape(const char*& Ptr) noexcept {
      switch (*Ptr) { 
        case '\'':case '\"':case '?':case '\\': //normal single char escape
        case 'a': case 'b': case 'f':case 'n': 
        case 'r': case 't': case 'v':
          Ptr++;
          return false;

        case 'x': //hexadecimal of unknown length
          Ptr++;
          if (!LexHex(*Ptr)) return true;
          while (LexHex(*Ptr)) Ptr++;
          return false;
          
        case 'u': //4 hex digits
          Ptr++;
          for (int i = 0; i < 4; i++) { 
            if (!LexHex(*Ptr)) return true;
            Ptr++;
          } //for
          return false;

        case 'U': //8 hex digits
          Ptr++;
          for (int i = 0; i < 8; i++) { 
            if (!LexHex(*Ptr)) return true;
            Ptr++;
          } //for
          return false;
        
        case '0':case '1':case '2':case '3': //octal escape
        case '4':case '5':case '6':case '7':
          Ptr++;
          for (int i = 0; i < 2; i++) {
            if (!LexOct(*Ptr)) return false;
            Ptr++;
          } //for
          return false;
        
        default: //incorrect escape
          Ptr++;
          return true;
          break;
      } //switch
    } //LexCharEscape


/*-------------------------- functions used by both --------------------------------------*/
    //gets physical line of a token for warnings and errors
    inline size_t getPhysicalLine(size_t offset) {
      Input* in = inputs.back();
      if (in->physLines.size() == 0) return in->logLines;
      const size_t* data = in->physLines.data();
      const size_t size = in->physLines.size()-1;

      while (in->currIndex < size && data[in->currIndex] < offset) //check amount of \\n
        in->currIndex++; //while
      return in->logLines+in->currIndex;
    } //getPhysicalLine

/*-------------------------- functions used by LexerPP --------------------------------------*/
    //helperfunctions
    Token LexIdentLiteralPP() noexcept;
    inline void skipLine() {
      Input* in = inputs.back();
      while (*in->ptr && *in->ptr != '\n') in->ptr++; //while
      if (*in->ptr == '\n') {
        in->logLines++;
        in->ptr++;
      }
    };
    void HandleInclude();
    void HandleDefine();
    void HandleUndefine();
    void HandleIfdef();
    void HandleIfndef();


    bool EvalPPIfExp(std::vector<Token>& expr) {

    } //TODO

    //skip inactive block after #if statement
    inline void skipInactive() {
      Input* in = inputs.back();
      while (*in->ptr) { //while not end of file
        while (*in->ptr && *in->ptr != '\n') //skip all non endlines
          in->ptr++; //while

        if (*in->ptr == '\n') { //skip endline
          in->logLines++;
          in->ptr++;
        }

        while (*in->ptr == ' ' || *in->ptr == '\t') //while normal whitespace
          in->ptr++; //while

        if (*in->ptr == '#') { //if hash return else continue skipping
          return;
        }
      } //while
    } //skipInactive

    //Lexes macro replacement into a token vector
    //returns token vector
    inline std::vector<Token> LexReplace() {
      Input* in = inputs.back();
      std::vector<Token> replacement;
      Token tok;
      while (true) {
        while (LexWhite(*in->ptr)) { //skip whitespace
          if (*in->ptr == '\n' || !in->ptr) return replacement;
          in->ptr++;
        } //while
        tok = LexerC();
        replacement.emplace_back(tok);
      } //while
    } //LexReplace

    //appends Std header into input buffer
    inline void appendSTDHeader(const std::string& target) {
      std::filesystem::path temp;
      for (size_t i = 0; i < dirs.size(); i++) { //all directories
        std::cerr << dirs[i] << "\n";
        temp = dirs[i] / target;
        if (addFile(temp.string())) return;
      } //for
      std::cerr << "Include file not found: " 
                << target 
                << "\nLine: "
                <<  getPhysicalLine(inputs.back()->ptr-inputs.back()->base)
                << "\n\n";
      return;
    } //appendSTDHeader

    //appends user defined header into input buffer
    //falls back onto regular libraries
    inline void appendCUSHeader(const std::string& target) {
      Input* in = inputs.back();
      std::filesystem::path dir = std::filesystem::path(in->filePath).parent_path();

      std::filesystem::path file = dir / target; 
      if (addFile(file.string())) return;
      appendSTDHeader(target);
      return;
    } //appendCUSHeader

    //append file code, while skipping over escaped newlines
    //returns true upon succes 
    //returns false upon failure
    bool addFile(std::string target) {
      std::ifstream file(target);
      if(!file.is_open()) return false;
      Input* in = new Input;
      in->buffer.reserve(4096);
      in->filePath = target;
      char chunk[4096]; //chunk size
      bool backslash{false};

      size_t cap;
      char c;

      while (file.read(chunk, sizeof(chunk)) || file.gcount() > 0){ //read input in chunks
        cap = file.gcount();

        for (size_t i = 0; i < cap; ++i) {
          c = chunk[i];

          if (backslash) {
            if (c == '\n') {
              in->physLines.push_back(in->buffer.size());
              backslash = false;
              continue;
            } else {
              in->buffer.push_back('\\');
              backslash = false;
            }
          }

          if (c == '\\') {
            backslash = true;
          } else {
            in->buffer.push_back(c);
          }
        } //for
      } //while
      if (backslash) in->buffer.push_back('\\');
      in->buffer.push_back('\0');
      in->ptr = in->buffer.data();
      in->base = in->ptr;
      inputs.push_back(in);
      file.close();
      return true;
    } //addFile
};
#endif
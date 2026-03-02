#ifndef CONSTS_H  // if MY_HEADER_H is not defined
#define CONSTS_H  // define it now


constexpr uint16_t LE16(char a, char b) {
  return uint16_t(uint8_t(a))
        | (uint16_t(uint8_t(b)) << 8);
}

constexpr uint32_t LE32(char a, char b, char c, char d) {
  return uint32_t(uint8_t(a))
        | (uint32_t(uint8_t(b)) << 8)
        | (uint32_t(uint8_t(c)) << 16)
        | (uint32_t(uint8_t(d)) << 24);
}

constexpr uint64_t LE64(char a, char b, char c, char d, char e, char f, char g, char h) {
  return uint64_t(uint8_t(a))
        | (uint64_t(uint8_t(b)) << 8)
        | (uint64_t(uint8_t(c)) << 16)
        | (uint64_t(uint8_t(d)) << 24)
        | (uint64_t(uint8_t(e)) << 32)
        | (uint64_t(uint8_t(f)) << 40)
        | (uint64_t(uint8_t(g)) << 48)
        | (uint64_t(uint8_t(h)) << 56);
}

//16 bits 
constexpr uint16_t _IF = LE16('i','f');
constexpr uint16_t _DO = LE16('d','o');
constexpr uint16_t _FO = LE16('f','o');
constexpr uint16_t _IN = LE16('i','n');
constexpr uint16_t _LE = LE16('l','e');
constexpr uint16_t _NE = LE16('n','e');
constexpr uint16_t _RN = LE16('r','n');
constexpr uint16_t _ED = LE16('e','d');
constexpr uint16_t _OF = LE16('o','f');
constexpr uint16_t _CT = LE16('c','t');
constexpr uint16_t _IC = LE16('i','c');
constexpr uint16_t _CH = LE16('c','h');
constexpr uint16_t _UL = LE16('u','l');
constexpr uint16_t _DE = LE16('d','e');
constexpr uint16_t _MI = LE16('m','i');
constexpr uint16_t _NO = LE16('n','o');
constexpr uint16_t _NA = LE16('n','a');
constexpr uint16_t _PT = LE16('p','t');
constexpr uint16_t _EF = LE16('e','f');
constexpr uint16_t _MA = LE16('m','a');
constexpr uint16_t _GM = LE16('g','m');
constexpr uint16_t _UD = LE16('u','d');

//unsigned long suffix
constexpr uint16_t __UL = LE16('U','L');
constexpr uint16_t __uL = LE16('u','L');
constexpr uint16_t __Ul = LE16('U','l');
constexpr uint16_t __ul = LE16('u','l');

constexpr uint16_t __LU = LE16('L','U');
constexpr uint16_t __Lu = LE16('L','u');
constexpr uint16_t __lU = LE16('l','U');
constexpr uint16_t __lu = LE16('l','u');

//long long
constexpr uint16_t __ll = LE16('l','l');
constexpr uint16_t __lL = LE16('l','L');
constexpr uint16_t __Ll = LE16('L','l');
constexpr uint16_t __LL = LE16('L','L');

//32 bits
constexpr uint32_t _AUTO = LE32('a','u','t','o');
constexpr uint32_t _CASE = LE32('c','a','s','e');
constexpr uint32_t _CHAR = LE32('c','h','a','r');
constexpr uint32_t _ELSE = LE32('e','l','s','e');
constexpr uint32_t _ELIF = LE32('e','l','i','f');
constexpr uint32_t _LINE = LE32('l','i','n','e');
constexpr uint32_t _ENUM = LE32('e','n','u','m');
constexpr uint32_t _GOTO = LE32('g','o','t','o');
constexpr uint32_t _LONG = LE32('l','o','n','g');
constexpr uint32_t _VOID = LE32('v','o','i','d');
constexpr uint32_t _BREA = LE32('b','r','e','a');
constexpr uint32_t _CONS = LE32('c','o','n','s');
constexpr uint32_t _UNIO = LE32('u','n','i','o');
constexpr uint32_t _WHIL = LE32('w','h','i','l');
constexpr uint32_t __BOO = LE32('_','B','o','o');
constexpr uint32_t _SHOR = LE32('s','h','o','r');
constexpr uint32_t _FLOA = LE32('f','l','o','a');
constexpr uint32_t _DOUB = LE32('d','o','u','b');
constexpr uint32_t _INLI = LE32('i','n','l','i');
constexpr uint32_t _RETU = LE32('r','e','t','u');
constexpr uint32_t _SIGN = LE32('s','i','g','n');
constexpr uint32_t _SIZE = LE32('s','i','z','e');
constexpr uint32_t _STRU = LE32('s','t','r','u');
constexpr uint32_t _STAT = LE32('s','t','a','t');
constexpr uint32_t _SWIT = LE32('s','w','i','t');
constexpr uint32_t _TYPE = LE32('t','y','p','e');
constexpr uint32_t _EXTE = LE32('e','x','t','e');
constexpr uint32_t _DEFA = LE32('d','e','f','a');
constexpr uint32_t __ATO = LE32('_','A','t','o');
constexpr uint32_t _NULL = LE32('n','u','l','l');
constexpr uint32_t _ALIG = LE32('a','l','i','g');
constexpr uint32_t _NQUA = LE32('n','q','u','a');
constexpr uint32_t _ENDI = LE32('e','n','d','i');
constexpr uint32_t _UNDE = LE32('u','n','d','e');
constexpr uint32_t _ERRO = LE32('e','r','r','o');
constexpr uint32_t _IFDE = LE32('i','f','d','e');
constexpr uint32_t _DEFI = LE32('d','e','f','i');
constexpr uint32_t _PRAG = LE32('p','r','a','g');
constexpr uint32_t _IFND = LE32('i','f','n','d');
constexpr uint32_t _INCL = LE32('i','n','c','l');
constexpr uint32_t __PRA = LE32('_','P','r','a');

constexpr uint64_t _CONTINUE = LE64('c','o','n','t','i','n','u','e');
constexpr uint64_t _RESTRICT = LE64('r','e','s','t','r','i','c','t');
constexpr uint64_t _REGISTER = LE64('r','e','g','i','s','t','e','r');
constexpr uint64_t __GENERIC = LE64('_','G','e','n','e','r','i','c');
constexpr uint64_t _UNSIGNED = LE64('u','n','s','i','g','n','e','d');
constexpr uint64_t _VOLATILE = LE64('v','o','l','a','t','i','l','e');

constexpr uint64_t _TYPEOF_U = LE64('t','y','p','e','o','f','_','u');

static inline bool LexDig(unsigned char o) noexcept {return o >= '0' && o <= '9';}
static inline bool LexIdStart(unsigned char o) noexcept {return (o >= 'a' && o <= 'z') || (o >= 'A' && o <= 'Z') || o == '_';}
static inline bool LexIdRest(unsigned char o) noexcept {return LexIdStart(o) || LexDig(o);}
static inline bool LexWhite(unsigned char o) noexcept {return o == ' ' || o == '\n' || o == '\t' || o == '\r';}
static inline bool LexHex(unsigned char o) noexcept {return LexDig(o) || (o >= 'A' && o <= 'F') || (o >= 'a' && o <= 'f');}
static inline bool LexOct(unsigned char o) noexcept {return o >= '0' && o <= '7';}

static inline bool LexLL(uint16_t o) noexcept {return o == __LL || o == __ll || o == __Ll || o == __lL;}
static inline bool LexUL(uint16_t o) noexcept {return o == __UL || o == __Ul || o == __uL || o == __ul;}
static inline bool LexLU(uint16_t o) noexcept {return o == __LU || o == __lU || o == __Lu || o == __lu;}
static inline bool LexLLU(uint16_t o1, const char o2) noexcept {return LexLL(o1) && (o2 == 'U' || o2 == 'u');}
static inline bool LexULL(uint16_t o1, const char o2) noexcept {return LexUL(o1) && (o2 == 'L' || o2 == 'l');}

static inline bool LexSuf1(unsigned char o) noexcept {return o == 'U' || o == 'L' || o == 'u' || o == 'l';}
static inline bool LexSuf2(uint16_t o) noexcept {return LexUL(o) || LexLL(o) || LexLU(o);}
static inline bool LexSuf3(uint16_t o1, const char o2) noexcept {return LexULL(o1, o2) || LexLLU(o1, o2);}

static inline uint16_t loadHW(const char* o) noexcept {
  uint16_t v;
  std::memcpy(&v, o, 2);
  return v;
}
static inline uint32_t loadW(const char* o) noexcept {
  uint32_t v;
  std::memcpy(&v, o, 4);
  return v;
}
static inline uint64_t loadDW(const char* o) noexcept {
  uint64_t v;
  std::memcpy(&v, o, 8);
  return v;
}

#endif
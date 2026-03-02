/* ============================================================
   BIG C LEXER STRESS TEST
   Purpose: Measure lexer throughput, not correctness
   ============================================================ */

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/* ---------- macro spam ---------- */
#define A0 0
#define A1 1
#define A2 2
#define A3 3
#define A4 4
#define A5 5
#define A6 6
#define A7 7
#define A8 8
#define A9 9

#define MUL(a,b) ((a)*(b))
#define ADD(a,b) ((a)+(b))
#define STR(x) #x
#define CAT(a,b) a##b

/* ---------- typedef soup ---------- */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char i8;
typedef signed int i32;
typedef double f64;
typedef double i64;

/* ---------- enums ---------- */
enum TokenKind { 
    TOK_EOF,
    TOK_IDENT,
    TOK_INT,
    TOK_FLOAT,
    TOK_STRING,
    TOK_CHAR,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_PERCENT,
    TOK_EQ,
    TOK_NEQ,
    TOK_LT,
    TOK_GT,
    TOK_LTE,
    TOK_GTE,
    TOK_AND,
    TOK_OR,
    TOK_XOR,
    TOK_SHL,
    TOK_SHR,
};

/* ---------- struct nesting ---------- */
struct Node {
    struct Node* left;
    struct Node* right;
    union {
        i64 ivalue;
        f64 fvalue;
        const char* svalue;
    } data;
};

/* ---------- giant comment ----------
   Lorem ipsum dolor sit amet, consectetur adipiscing elit.
   Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.
   Escapes: \n \t \\ \" \' \xFF \123
   ================================== */

/* ---------- functions ---------- */
static inline u64 hash_u64(u64 x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

int fibonacci(int n) {
    if (n <= 1) return n;
    int a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        int tmp = a + b;
        a = b;
        b = tmp;
    }
    return b;
}

void stress_literals(void) {
    int a = 123;
    int b = 0xDEADBEEF;
    int c = 0755;
    unsigned long long d = 18446744073709551615ULL;
    float e = 3.1415926f;
    double f = 1.23e-10;
    double g = 0.00000000000000000001;
    char h = '\n';
    char i = '\x41';
    char j = '\101';
    const char* s =
        "this is a very long string with escapes \n\t\\\" "
        "and continued across lines "
        "to stress the lexer";
}

/* ---------- repetition block ---------- */
#define REPEAT_BLOCK(N)            \
void func_##N(void) {              \
    for (int i = 0; i < 100; ++i){ \
        printf("N=%d i=%d\n", N, i); \
    }                              \
}

REPEAT_BLOCK(1)
REPEAT_BLOCK(2)
REPEAT_BLOCK(3)
REPEAT_BLOCK(4)
REPEAT_BLOCK(5)
REPEAT_BLOCK(6)
REPEAT_BLOCK(7)
REPEAT_BLOCK(8)
REPEAT_BLOCK(9)
REPEAT_BLOCK(10)
REPEAT_BLOCK(11)
REPEAT_BLOCK(12)
REPEAT_BLOCK(13)
REPEAT_BLOCK(14)
REPEAT_BLOCK(15)
REPEAT_BLOCK(16)
REPEAT_BLOCK(17)
REPEAT_BLOCK(18)
REPEAT_BLOCK(19)
REPEAT_BLOCK(20)

/* ---------- control-flow madness ---------- */
int chaos(int x) {
    switch (x) {
        case 0: return x ? x : -x;
        case 1: return x << 2;
        case 2: return x >> 1;
        case 3: return x & 0xff;
        case 4: return x | 0xdead;
        case 5: return x ^ 0xbeef;
        default:
            while (x-- > 0) {
                if (x % 3 == 0) continue;
                if (x == 42) break;
            }
    }
    return x;
}

int main(void) {

    for (int i = 0; i < 1000; ++i) {
        printf("%d %llu\n", i, hash_u64((u64)i));
    }
    return 0;
}

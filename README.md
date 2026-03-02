PP lexer: 
    evalexpression for ifs elifs etc...
    check macros for an existing macro
    line
    error
    pragmas

normal lexer: 
    octal
    hexadecimal
    binary

    raw string literals R"(hello)"

    add cerr warning messages for ERROR tokens



need to do some restructuring and refactoring
functions are a mess rn and way too long

lexer class = 160 lines :/
pplexer = 400 lines :(
clexer = 200 lines :/

split over more files 
    pp lexer file.cc
    c lexer file.cc
    other structs/arena file???.cc

idc about trigraphs they stupid
// (C) 2013 Kim, Taegyoon
// Paren language core

#pragma once
#ifndef LIBPAREN_H
#define LIBPAREN_H

#include <iostream>
#include <sstream>
#include <cstdio>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <unordered_map>
#include <map>
#include <ctime>

using namespace std;

struct node {
    enum {T_NIL, T_INT, T_DOUBLE, T_BOOL, T_STRING, T_SYMBOL, T_LIST} type;
    enum builtin {PLUS, MINUS, MUL, DIV, CARET, PERCENT, SQRT, INC, DEC, PLUSPLUS, MINUSMINUS, FLOOR, CEIL, LN, LOG10, RAND,
        EQEQ, NOTEQ, LT, GT, LTE, GTE, ANDAND, OROR, NOT,
        IF, WHEN, FOR, WHILE,
        STRLEN, STRCAT, CHAR_AT, CHR,
        INT, DOUBLE, STRING, READ_STRING, TYPE, SET,
        EVAL, QUOTE, FN, LIST, APPLY, MAP, FILTER, RANGE, NTH, LENGTH, BEGIN,
        PR, PRN, EXIT};
    union {
        int v_int;
        double v_double;
        bool v_bool;
    };
    string v_string;
    vector<node> v_list;

    inline node();
    inline node(int a);
    inline node(double a);
    inline node(bool a);
    inline node(const string &a);
    inline node(const vector<node> &a);

    inline int to_int(); // convert to int
    inline double to_double(); // convert to double
    inline string to_str(); // convert to string
    inline string type_str();
    inline string str_with_type();
};

struct paren {
    const char *VERSION;
    paren();

    inline double rand_double();
    vector<node> parse(string s);

    unordered_map<string, int> builtin_map;
    unordered_map<string, node> global_env; // variables

    node eval(const node &n);
    node eval_all(const vector<node> &lst);
    void print_symbols();
    void print_functions();
    void print_logo();
    void prompt();
    void prompt2();
    inline void init();
    inline node eval_string(string &s);
    inline void eval_print(string &s);
    void repl(); // read-eval-print loop
}; // struct paren
#endif

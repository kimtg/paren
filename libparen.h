// (C) 2013 Kim, Taegyoon
// Paren language core

#pragma once
#ifndef LIBPAREN_H
#define LIBPAREN_H

#include <iostream>
#include <string>
#include <cstdio>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <map>
#include <ctime>

#define PAREN_VERSION "1.5.14"

namespace libparen {
    using namespace std;

	struct environment;

    struct node {
        enum {T_NIL, T_INT, T_DOUBLE, T_BOOL, T_STRING, T_SYMBOL, T_LIST, T_BUILTIN, T_FN} type;
        enum builtin {PLUS, MINUS, MUL, DIV, CARET, PERCENT, SQRT, INC, DEC, PLUSPLUS, MINUSMINUS, FLOOR, CEIL, LN, LOG10, RAND,
            EQEQ, NOTEQ, LT, GT, LTE, GTE, ANDAND, OROR, NOT,
            IF, WHEN, FOR, WHILE,
            STRLEN, STRCAT, CHAR_AT, CHR,
            INT, DOUBLE, STRING, READ_STRING, TYPE, SET,
            EVAL, QUOTE, FN, LIST, APPLY, FOLD, MAP, FILTER, RANGE, NTH, LENGTH, BEGIN,
            PR, PRN, EXIT, SYSTEM, CONS, DEFMACRO, READ_LINE, SLURP, SPIT};
        union {
            int v_int;
            double v_double;
            bool v_bool;
			node *p_node; // if T_SYMBOL, cached address of the data
			environment *outer_env; // if T_FN
        };
        string v_string;
        vector<node> v_list;
		int code; // if T_SYMBOL, code for faster access

        node();
        node(int a);
        node(double a);
        node(bool a);        
        node(const string &a);
        node(const vector<node> &a);

        int to_int(); // convert to int
        double to_double(); // convert to double
        string to_string(); // convert to string
        string type_str();
        string str_with_type();
    };

    struct environment {
        map<int, node> env;
        environment *outer;
        environment();
        environment(environment *outer);
        node &get(int code);
		node &get(node &k);
		node &set(node &k, node &v);
    };

    struct paren {
        paren();

        inline double rand_double();
        vector<string> tokenize(const string &s);
        vector<node> parse(const string &s);

        environment global_env; // variables
                
        node eval(node &n, environment &env);        
        node eval_all(vector<node> &lst);
        node compile(node &n);
        vector<node> compile_all(vector<node> &lst);
        void print_logo();
        void prompt();
        void prompt2();
        inline void init();
        node eval_string(string &s);
        node eval_string(const char* s);
        inline void eval_print(string &s);
        void repl(); // read-eval-print loop

        node &get(const char* name);
        void set(const char* name, node value);
    }; // struct paren

	bool slurp(string filename, string &str);
	int spit(string filename, const string &str);
} // namespace libparen
#endif

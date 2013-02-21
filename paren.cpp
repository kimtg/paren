// (C) 2013 Kim, Taegyoon
// The Paren Programming Language

#include <iostream>
#include <sstream>
#include <cstdio>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <unordered_map>
#include <ctime>
#include <memory>
using namespace std;

inline void print_logo() {
    puts(
"Paren (C) 2013 Kim, Taegyoon\n\
Press Enter key twice to evaluate.\n\
Functions:\n\
+ - * / ^ % sqrt inc dec ++ -- floor ceil ln log10 e pi rand +' *'\n\
== != < > <= >= && ||\n\
if when for while\n\
dup swap pop stack->string\n\
'string [string] eval-string strlen strcat char-at chr\n\
string double parse type get set\n\
(list) eval-list\n\
pr prn clear exit\n\
; end-of-line comment");
}

struct node {
    enum {T_NIL, T_INT, T_DOUBLE, T_STRING, T_SYMBOL, T_LIST} type;
    enum builtin {PLUS, MINUS, MUL, DIV, CARET, PERCENT, SQRT, INC, DEC, PLUSPLUS, MINUSMINUS, FLOOR, CEIL, LN, LOG10, E, PI, RAND, PLUSQ, MULQ,
        EQEQ, NOTEQ, LT, GT, LTE, GTE, ANDAND, OROR,
        IF, WHEN, FOR, WHILE,
        DUP, SWAP, POP, STACK2STRING,
        EVAL_STRING, STRLEN, STRCAT, CHAR_AT, CHR,
        STRING, DOUBLE, PARSE, TYPE, GET, SET,
        EVAL_LIST,
        PR, PRN, CLEAR, EXIT};
    union {
        int v_int;
        double v_double;
    };
    shared_ptr<string> v_string;
    shared_ptr<vector<node> > v_list;

    inline node(): type(T_NIL) {}
    inline node(int a): type(T_INT), v_int(a) {}
    inline node(double a): type(T_DOUBLE), v_double(a) {}
    inline node(shared_ptr<string> a): type(T_STRING), v_string(a) {}
    inline node(shared_ptr<vector<node> > a): type(T_LIST), v_list(a) {}

    inline int to_int() { // convert to int
        switch (type) {
        case T_INT:
            return v_int;
        case T_DOUBLE:
            return (int) v_double;
        case T_STRING:
            return atoi(v_string->c_str());
        default:
            return 0;
        }
    }

    inline double to_dbl() { // convert to double
        switch (type) {
        case T_INT:
            return v_int;
        case T_DOUBLE:
            return v_double;
        case T_STRING:
            return atof(v_string->c_str());
        default:
            return 0.0;
        }
    }
    inline string to_str() { // convert to string
        stringstream ss;
        ss.precision(20);
        switch (type) {
        case T_INT:
            ss << v_int; break;
        case T_DOUBLE:
            ss << v_double; break;
        case T_STRING:
            ss << *v_string; break;
        case T_LIST:
            {
                ss << '(';
                int size = v_list->size();
                int i = 0;
                for (vector<node>::iterator iter = v_list->begin(); iter != v_list->end(); iter++) {
                    ss << iter->to_str();                    
                    if (++i != size) ss << ' ';
                }
                ss << ')';
                break;
            }
        }
        return ss.str();
    }
    inline string type_str() {
        switch (type) {
        case T_NIL:
            return "nil";
        case T_INT:
            return "int";
        case T_DOUBLE:
            return "double";
        case T_STRING:
            return "string";
        case T_LIST:
            return "list";
        default:
            return "invalid type";
        }
    }
    inline string str_with_type() {
        return to_str() + ' ' + type_str();
    }    
};

inline double rand_double() {
    return (double) rand() / ((double) RAND_MAX + 1.0);
}

shared_ptr<vector<node> > parse(string s) {
    s += ' '; // sentinel
    shared_ptr<vector<node> > ret(new vector<node>());
    string acc; // accumulator
    int pos = 0;
    int last = s.size() - 1;
    for (;pos <= last; pos++) {
        char c = s[pos];
        if (c == ' ' || c == '\r' || c == '\n' || c == ';') {
            if (c == ';') { // end-of-line comment
                pos++;
                while (pos <= last && s[pos] != '\n') pos++;
            }            
            string tok = acc;
            acc = "";
            if (tok.size() == 0) continue;

            if (tok[0] == '\'') { // left-quoted string
                ret->push_back(node(shared_ptr<string>(new string(tok.substr(1)))));
            } else if (tok[0] == '[') { // bracket-quoted string
                ret->push_back(node(shared_ptr<string>(new string(tok.substr(1)))));
            } else if (tok[0] == '(') { // list
                ret->push_back(parse(tok.substr(1)));
            } else if (isdigit(tok[0]) || tok[0] == '-' && isdigit(tok[1])) { // number
                if (tok.find('.') != string::npos || tok.find('e') != string::npos) { // double
                    ret->push_back(node(atof(tok.c_str())));
                } else {
                    ret->push_back(node(atoi(tok.c_str())));
                }
            } else { // variable get
                node n;
                n.type = node::T_SYMBOL;
                n.v_string = shared_ptr<string>(new string(tok));
                ret->push_back(n);
            }
        } else if (acc.size() == 0 && c == '[') { // beginning of string
            int numBracket = 1;
            acc += '[';
            pos++;
            while (true) {
                switch (s[pos]) {
                case '[': numBracket++; break;
                case ']': numBracket--; break;
                }
                if (numBracket <= 0) break;
                acc += s[pos];
                pos++;
            }
        } else if (acc.size() == 0 && c == '(') { // beginning of list
            int numBracket = 1;
            acc += '(';
            pos++;
            while (true) {
                switch (s[pos]) {
                case '(': numBracket++; break;
                case ')': numBracket--; break;
                }
                if (numBracket <= 0) break;
                acc += s[pos];
                pos++;
            }
        } else {
            acc += c;
        }
    }    
    return ret;
}

unordered_map<string, int> builtin_map;
unordered_map<string, shared_ptr<node> > vars; // variables

shared_ptr<node> eval(node &n) {
    vector<node> stk;
    shared_ptr<node> ret;
    
    switch (n.type) {
    case node::T_NIL:
    case node::T_INT:
    case node::T_DOUBLE:
    case node::T_STRING:
        {
            ret.reset(new node(n));
            break;
        }
    case node::T_SYMBOL:
        {
            auto found = vars.find(*n.v_string);
            if (found == vars.end()) {
                cerr << "Unknown variable: [" << *n.v_string << "]" << endl;
                ret.reset(new node());
            }
            else {
                ret = found->second;
            }
            break;
        }
    case node::T_LIST: // function
        {
            node &func = n.v_list->at(0);
            auto found = builtin_map.find(*func.v_string);
            if (found == builtin_map.end()) {
                cerr << "Unknown function: [" << func.to_str() << "]" << endl;
            }
            else {
                switch(found->second) {
                case node::PLUS:
                    {
                        if (n.v_list->at(1).type == node::T_INT) {
                            int sum = 0;
                            for (vector<node>::iterator i = n.v_list->begin() + 1; i != n.v_list->end(); i++) {
                                sum += eval(*i)->to_int();
                            }
                            ret.reset(new node(sum));
                        }
                        else {
                            double sum = 0;
                            for (vector<node>::iterator i = n.v_list->begin() + 1; i != n.v_list->end(); i++) {
                                sum += eval(*i)->to_dbl();
                            }
                            ret.reset(new node(sum));
                        }
                        break;
                    }
                }
            }
            break;
        }
    default:
        cerr << "Unknown type" << endl;
    }
    return ret;
}

shared_ptr<node> eval_all(shared_ptr<vector<node> > lst) {
    vector<node> stk;
    shared_ptr<node> ret(new node());
    for (vector<node>::iterator iter = lst->begin(); iter != lst->end(); iter++) {
        ret = eval(*iter);
    }
    return ret;
}

void prompt() {
    printf("> ");
}

void prompt2() {
    printf("  ");
}

inline void init() {
    srand((unsigned int) time(0));
    vars["e"].reset(new node(2.71828182845904523536));
    vars["pi"].reset(new node(3.14159265358979323846));

    builtin_map["+"] = node::PLUS;
    builtin_map["-"] = node::MINUS;
    builtin_map["*"] = node::MUL;
    builtin_map["/"] = node::DIV;
    builtin_map["^"] = node::CARET;
    builtin_map["%"] = node::PERCENT;
    builtin_map["sqrt"] = node::SQRT;
    builtin_map["inc"] = node::INC;
    builtin_map["dec"] = node::DEC;
    builtin_map["++"] = node::PLUSPLUS;
    builtin_map["--"] = node::MINUSMINUS;
    builtin_map["floor"] = node::FLOOR;
    builtin_map["ceil"] = node::CEIL;
    builtin_map["ln"] = node::LN;
    builtin_map["log10"] = node::LOG10;
    builtin_map["e"] = node::E;
    builtin_map["pi"] = node::PI;
    builtin_map["rand"] = node::RAND;
    builtin_map["+'"] = node::PLUSQ;
    builtin_map["*'"] = node::MULQ;
    builtin_map["=="] = node::EQEQ;
    builtin_map["!="] = node::NOTEQ;
    builtin_map["<"] = node::LT;
    builtin_map[">"] = node::GT;
    builtin_map["<="] = node::LTE;
    builtin_map[">="] = node::GTE;
    builtin_map["&&"] = node::ANDAND;
    builtin_map["||"] = node::OROR;
    builtin_map["if"] = node::IF;
    builtin_map["when"] = node::WHEN;
    builtin_map["for"] = node::FOR;
    builtin_map["while"] = node::WHILE;
    builtin_map["dup"] = node::DUP;
    builtin_map["swap"] = node::SWAP;
    builtin_map["pop"] = node::POP;
    builtin_map["stack->string"] = node::STACK2STRING;
    builtin_map["strlen"] = node::STRLEN;
    builtin_map["strcat"] = node::STRCAT;
    builtin_map["char-at"] = node::CHAR_AT;
    builtin_map["chr"] = node::CHR;
    builtin_map["string"] = node::STRING;
    builtin_map["double"] = node::DOUBLE;
    builtin_map["parse"] = node::PARSE;
    builtin_map["type"] = node::TYPE;
    builtin_map["eval-string"] = node::EVAL_STRING;
    builtin_map["eval-list"] = node::EVAL_LIST;
    builtin_map["get"] = node::GET;
    builtin_map["set"] = node::SET;
    builtin_map["pr"] = node::PR;
    builtin_map["prn"] = node::PRN;
    builtin_map["clear"] = node::CLEAR;
    builtin_map["exit"] = node::EXIT;
}

#define EP cout << eval_all(parse(line))->str_with_type() << endl;

// read-eval-print loop
void repl() {    
    while (true) {
        prompt();
        string line;
        if (!getline(cin, line)) {
            EP
            return;
        }
        string line2;
        while (true) {
            prompt2();
            if (!getline(cin, line2)) {
                EP
                return;
            }
            line += '\n' + line2;
            if (line2.size() == 0) {
                EP
                break;
            }
        }
    }
}

int main() {
    print_logo();
    init();
    repl();
    puts("");
}

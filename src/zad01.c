/* C99 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { NODE_VALUE, NODE_EXPRESSION } NodeType;

struct Node;

typedef struct Expression {
    char operator;
    struct Node *left;
    struct Node *right;
} Expression;

typedef union {
    float value;
    Expression expression;
} NodeData;

typedef struct Node {
    NodeType type;
    NodeData data;
} Node;

float calculate_node(Node node) {
    if (node.type == NODE_VALUE) {
        return node.data.value;
    }
    float l = calculate_node(*node.data.expression.left);
    float r = calculate_node(*node.data.expression.right);
    switch (node.data.expression.operator) { // switch do wyboru działania
    case '+': return l + r;
    case '-': return l - r;
    case '*': return l * r;
    case '/': return l / r;
    default:  return 0.0f;
    }
}


//tworzenie węzła zawierajacego wartość
Node* make_value(float value) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) exit(EXIT_FAILURE);
    node->type = NODE_VALUE;
    node->data.value = value;
    return node;
}

//tworzenie wezla zawierajacego wyrazenie
Node* make_expression(char operator, Node *left, Node *right) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) exit(EXIT_FAILURE);
    node->type = NODE_EXPRESSION;
    node->data.expression.operator = operator;
    node->data.expression.left = left;
    node->data.expression.right = right;
    return node;
}

//usuwanie wezla
void free_node(Node *node) {
    if (node == NULL) return;
    if (node->type == NODE_EXPRESSION) {
        free_node(node->data.expression.left);
        free_node(node->data.expression.right);
    }
    free(node);
}

//wyswietlanie drzewa
void print_tree(const Node *node) {
    switch (node->type) { //sprawdzanie typu wezla
    case NODE_VALUE:
        printf("%.4f", node->data.value);
        break;
    case NODE_EXPRESSION:
        printf("(%c ", node->data.expression.operator);
        print_tree(node->data.expression.left);
        printf(" ");
        print_tree(node->data.expression.right);
        printf(")");
        break;
    }
}

/* ---------- tokenizer ---------- */

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    float value;     /* dla TOKEN_NUMBER */
    char op;         /* dla TOKEN_OPERATOR */
} Token;

#define MAX_TOKENS 64

size_t tokenize(const char *text, Token *tokens, size_t max_tokens) {
    size_t n = 0;
    const char *s = text;
    while (n + 1 < max_tokens) {
        while (*s == ' ') s++;
        if (*s == '\0') break;
        if (isdigit((unsigned char)*s) || *s == '.') {
            char *end;
            tokens[n].type = TOKEN_NUMBER;
            tokens[n].value = strtof(s, &end);
            s = end;
        } else if (*s == '(') {
            tokens[n].type = TOKEN_LPAREN;
            s++;
        } else if (*s == ')') {
            tokens[n].type = TOKEN_RPAREN;
            s++;
        } else {
            tokens[n].type = TOKEN_OPERATOR;
            tokens[n].op = *s;
            s++;
        }
        n++;
    }
    tokens[n].type = TOKEN_END;
    return n + 1;
}

/* ---------- parser ---------- */

static Token tokens[MAX_TOKENS];
static size_t pos;

static const Token *peek(void) {
    return &tokens[pos];
}

static const Token *next(void) {
    return &tokens[pos++];
}

static int peek_is_op(char a, char b) {
    const Token *t = peek();
    return t->type == TOKEN_OPERATOR && (t->op == a || t->op == b);
}

static Node *parse_expression(void);  //deklaracja

static Node *parse_factor(void) {
    const Token *t = next();
    if (t->type == TOKEN_LPAREN) {
        Node *inner = parse_expression();
        next();                        /* pomiń ')' */
        return inner;
    }
    return make_value(t->value);
}

static Node *parse_term(void) {
    Node *left = parse_factor();
    while (peek_is_op('*', '/')) {
        char op = next()->op;
        Node *right = parse_factor();
        left = make_expression(op, left, right);
    }
    return left;
}

static Node *parse_expression(void) {  //definicja
    Node *left = parse_term();
    while (peek_is_op('+', '-')) {
        char op = next()->op;
        Node *right = parse_term();
        left = make_expression(op, left, right);
    }
    return left;
}

Node *parse_string(const char *text) {
    tokenize(text, tokens, MAX_TOKENS);
    pos = 0;
    return parse_expression();
}



int main(void) {
    char line[256];
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == 'q' && line[1] == '\0') {
            break;
        }
        Node *root = parse_string(line); // parsowanie wejscia
        print_tree(root); // wyswietlenie drzewa
        printf("\n");
        printf("result: %.4f\n", calculate_node(*root));
        free_node(root);
    }
    return 0;
}
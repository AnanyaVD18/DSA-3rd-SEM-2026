#include <stdio.h>
#include <string.h>

#define MAX 100

char infix[MAX], postfix[MAX], s[MAX];

int top = -1;

void push(char sym);
char pop(void);
int preced(char sym);
void infix_to_postfix(char infix[], char postfix[]);

void push(char sym)
{
    if (top == MAX - 1)
    {
        printf("Stack overflow\n");
        return;
    }

    s[++top] = sym;
}

char pop(void)
{
    if (top == -1)
        return '\0';

    return s[top--];
}

int preced(char sym)
{
    switch (sym)
    {
        case '^': return 3;

        case '*':
        case '/':
        case '%': return 2;

        case '+':
        case '-': return 1;

        case '(':
        case ')': return 0;

        case '#': return -1;
    }

    return -1;
}

void infix_to_postfix(char infix[], char postfix[])
{
    int index = 0, pos = 0;
    char sym, temp;

    top = -1;
    push('#');

    while (infix[index] != '\0')
    {
        sym = infix[index];

        if (sym == '(')
        {
            push(sym);
        }

        else if (sym == ')')
        {
            while (top >= 0 && s[top] != '('
                   && s[top] != '#')
            {
                postfix[pos++] = pop();
            }

            if (top >= 0 && s[top] == '(')
                pop();
        }

        else if (sym == '+' || sym == '-' ||
                 sym == '*' || sym == '/' ||
                 sym == '%' || sym == '^')
        {
            while (top >= 0 && s[top] != '(' &&
                   (preced(s[top]) > preced(sym) ||
                   (preced(s[top]) == preced(sym)
                    && sym != '^')))
            {
                temp = pop();
                postfix[pos++] = temp;
            }

            push(sym);
        }

        else
        {
            /* Operand: letter or digit */
            postfix[pos++] = sym;
        }

        index++;
    }

    while (top >= 0 && s[top] != '#')
    {
        postfix[pos++] = pop();
    }

    postfix[pos] = '\0';
}

int main(void)
{
    printf("Enter a valid infix expression: ");

    scanf("%99s", infix);

    infix_to_postfix(infix, postfix);

    printf("Infix expression: %s\n", infix);

    printf("Postfix expression: %s\n", postfix);

    return 0;
}
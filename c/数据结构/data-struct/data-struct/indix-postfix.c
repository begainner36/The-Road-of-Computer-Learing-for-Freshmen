//#include <stdio.h>
//#include <ctype.h>
//
//#define MAX 1024
//
//char stack[MAX];
//int top = -1;
//
//void push(char c) { if (top < MAX - 1) stack[++top] = c; }
//char pop(void) { return (top < 0) ? '\0' : stack[top--]; }
//char peek(void) { return (top < 0) ? '\0' : stack[top]; }
//int  is_empty(void) { return top == -1; }
//
//int is_operator(char c)
//{
//    return c == '+' || c == '-' || c == '*' || c == '/';
//}
//
//int prec(char op)
//{
//    switch (op)
//    {
//    case '+': case '-': return 1;
//    case '*': case '/': return 2;//定义*/优先级高于+-
//    default: return 0;
//    }
//}
//
//int main(void)
//{
//    char in[MAX], out[MAX];
//    int k = 0;
//
//    if (fgets(in, sizeof in, stdin) == NULL)
//        return 1;
//
//    for (int i = 0; in[i] != '\0'; i++)
//    {
//        char c = in[i];//简化书写
//
//        if (isspace((unsigned char)c))
//            continue;
//
//        if (isdigit((unsigned char)c))              /* 数字：整段输出 */
//        {
//            while (isdigit((unsigned char)in[i]))
//                out[k++] = in[i++];
//            out[k++] = ' ';
//            i--;
//        }
//        else if (c == '(')
//        {
//            push(c);
//        }
//        else if (c == ')')
//        {
//            while (!is_empty() && peek() != '(')
//            {
//                out[k++] = pop();
//                out[k++] = ' ';
//            }
//            if (!is_empty() && peek() == '(')
//                pop();                              /* 丢弃 '(' */
//        }
//        else if (is_operator(c))
//        {
//            while (!is_empty() && peek() != '(' && prec(peek()) >= prec(c))
//            {
//                out[k++] = pop();
//                out[k++] = ' ';
//            }
//            push(c);
//        }
//    }
//
//    while (!is_empty())                             /* 剩余运算符 */
//    {
//        out[k++] = pop();
//        out[k++] = ' ';
//    }
//
//    out[k] = '\0';
//    printf("%s\n", out);
//    return 0;
//}
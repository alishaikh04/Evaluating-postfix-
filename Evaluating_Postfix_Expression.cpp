#include <iostream>
using namespace std;

#define totalSize 50


//  ------------- CHARACTER STACK ----------------
int chartop = -1;
char *chararr;

void pushChar (char ch)
{
    if (chartop == totalSize - 1)
    {
        cout << "Stack OverFlow..." << endl;
        return;
    }

    chararr[++chartop] = ch;
}

char popChar ()
{
    if (chartop == -1)
    {
        cout << "Stack UnderFlow..." << endl;
        return 0;
    }

    return chararr[chartop--];
}

char topmost ()
{
    if (chartop == -1) 
    return -1;
    return chararr[chartop];
}

// --------------- INTEGER STACK --------------------

int inttop = -1;
int *intarr;

void pushInt (int num)
{
    if (inttop == totalSize - 1)
    {
        cout << "Stack OverFlow..." << endl;
        return;
    }

     intarr[++inttop] = num;
}

int popInt ()
{
    if (inttop == -1)
    {
        cout << "Stack UnderFlow..." << endl;
        return 0;
    }

    return intarr[inttop--];
}

// --------- STORE VALUE / SET VALUE / GET VALUE --------------

int top = -1;
char arrcharacter [totalSize];
int arrInteger [totalSize];

void storeValue (char character)
{
    for (int i = 0; i <= top; i++)
    {
        if (arrcharacter[i] == character)
        return;
    }

    arrcharacter[++top] = character;
    arrInteger [top] = 0;
}

void setValue (int number, char character)
{
    for (int i = 0; i <= top; i++)
    {
        if (arrcharacter[i] == character) 
        {
            arrInteger[i] = number;
            return;
        }
    }
}

int getValue (char character)
{
    for (int i = 0; i <= top; i++)
    {
       if (arrcharacter[i] == character)
       {
        return arrInteger[i];
       }
    }
    return 0;
}


// --------- PRECEDENCE / OPERATOR -----------------

char precedence (char exp)
{
    return ( exp == '%' || exp == '*' || exp == '/' || exp == '+' || exp == '-' ||
            exp == '>' || exp == '<' || exp == '=' || exp == '&' || exp == '|');
} 

int isOperator (char ch)
{
   switch (ch)
   {
   case '*':
   case '/':
   case '%':
     return 5;
 
   case '+':
   case '-':
      return 4;

   case '=':
   case '>':
   case '<':
     return 3;
     
   case '&':
   return 2;

   case '|':
    return 1;
   
   default:
    return 0;
   }
}



int main ()
{
    chararr = new char [totalSize];
    intarr = new int [totalSize];

    string infix = "";
    cout << "Enter Infix Expression : ";
    cin >> infix; 
    string postfix = "";


  for (int i = 0; i < infix.length(); i++)
  {
     char ch = infix[i];

     if (ch >= 'a' && ch <= 'z')
     {
        postfix += ch;
        storeValue(ch);
     }
     else if (ch >= 'A' && ch <= 'Z')
     {
        postfix += ch;
        storeValue(ch);
     }
     else if (ch >= '0' && ch <= '9')
     {
        postfix += ch;
     }
     else if (ch == '(')
     {
        pushChar(ch);
     }
     else if (ch == ')')
     {
        while (topmost() != '(')
        {
            postfix += popChar();
        }
        popChar();
     }
     else if (isOperator(ch))
     {
         while (chartop != -1 && precedence(topmost()) >= precedence(ch))
         {
           postfix += popChar();
         }
         pushChar(ch);
     }
  }

  while (chartop != -1)
  {
    postfix += popChar();
  }
  
  cout << "PostFix Expression : " << postfix << endl;

// ------- Replacing Value --------------

  cout << "Enter Value For the Variable : " << endl; 
  for (int i = 0; i <= top; i++)
  {
    int value;
    cout << arrcharacter[i] << " : ";
    cin >> value;
    setValue(value, arrcharacter[i]);
  }


// -------------- Evaluation of PostFix ---------------

for (int i = 0; i < postfix.length(); i++)
{
    char ch = postfix[i];

    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))
    {
        int value = getValue (ch);
        pushInt(value);
        cout << "Push " << ch << " = " << value << endl;
    } 

    else if (ch >= '0' && ch <= '9')
    {
            pushInt(ch - 48);
            cout << "Push : " << (ch - 48) << endl;    
    }
 
    else if (isOperator(ch))
    {
        int b = popInt();
        int a = popInt();
        int result = 0;

        if (ch == '/')  result = a / b;
        if (ch == '*')  result = a * b;
        if (ch == '%')  result = a % b;
        if (ch == '+')  result = a + b;
        if (ch == '-')  result = a - b;
      
        pushInt (result);

        cout << a << " " << ch << " " <<  b << " = " << result << endl;
    }
}

 cout << " Final Answer : " << popInt() << endl;

   return 0;
}


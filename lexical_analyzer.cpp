#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// ================= KEYWORDS =================

vector<string> keywords =
{
    "start",
    "stop",
    "show",
    "take",
    "num",
    "text",
    "check",
    "repeat"
};

// ================= HELPER FUNCTIONS =================

// Check keyword
bool isKeyword(string str)
{
    for(string k : keywords)
    {
        if(str == k)
        {
            return true;
        }
    }

    return false;
}

// Check identifier
// Pattern: [0-9]+[A-Za-z]+

bool isIdentifier(string str)
{
    int i = 0;

    while(i < str.length() && isdigit(str[i]))
    {
        i++;
    }

    if(i == 0)
    {
        return false;
    }

    bool hasLetter = false;

    while(i < str.length())
    {
        if(isalpha(str[i]))
        {
            hasLetter = true;
        }
        else
        {
            return false;
        }

        i++;
    }

    return hasLetter;
}

// Check number
// Pattern: [0-9]+(\.[0-9]+)?

bool isNumber(string str)
{
    bool dotFound = false;

    if(str[0] == '.')
    {
        return false;
    }

    for(char c : str)
    {
        if(c == '.')
        {
            if(dotFound)
            {
                return false;
            }

            dotFound = true;
        }
        else if(!isdigit(c))
        {
            return false;
        }
    }

    return true;
}

// Check operator

bool isOperator(char c)
{
    return c=='+' ||
           c=='-' ||
           c=='*' ||
           c=='/' ||
           c=='=' ||
           c=='<' ||
           c=='>';
}

// Check delimiter

bool isDelimiter(char c)
{
    return c=='(' ||
           c==')' ||
           c=='{' ||
           c=='}' ||
           c==';' ||
           c==',';
}

// ================= TOKENIZER =================

void tokenize(string code)
{
    int i = 0;

    while(i < code.length())
    {
        // Ignore spaces
        if(isspace(code[i]))
        {
            i++;
            continue;
        }

        // STRING
        if(code[i] == '"')
        {
            string str = "\"";
            i++;

            while(i < code.length() && code[i] != '"')
            {
                str += code[i];
                i++;
            }

            if(i < code.length())
            {
                str += "\"";

                cout << "string : " << str << endl;

                i++;
            }
            else
            {
                cout << "Lexical Error : Unterminated string" << endl;
            }

            continue;
        }

        // IDENTIFIER / NUMBER / KEYWORD

        if(isalnum(code[i]) || code[i] == '.')
        {
            string token;

            while(i < code.length() &&
                 (isalnum(code[i]) || code[i] == '.'))
            {
                token += code[i];
                i++;
            }

            if(isKeyword(token))
            {
                cout << "keyword : " << token << endl;
            }
            else if(isIdentifier(token))
            {
                cout << "identifier : " << token << endl;
            }
            else if(isNumber(token))
            {
                cout << "num : " << token << endl;
            }
            else
            {
                cout << "Lexical Error : " << token << endl;
            }

            continue;
        }

        // DOUBLE OPERATOR

        if(code[i] == '=' && i + 1 < code.length() && code[i+1] == '=')
        {
            cout << "operator : ==" << endl;
            i += 2;
            continue;
        }

        // OPERATOR

        if(isOperator(code[i]))
        {
            cout << "operator : " << code[i] << endl;
            i++;
            continue;
        }

        // DELIMITER

        if(isDelimiter(code[i]))
        {
            cout << "delimiter : " << code[i] << endl;
            i++;
            continue;
        }

        // UNKNOWN SYMBOL

        cout << "Lexical Error : " << code[i] << endl;

        i++;
    }
}

// ================= MAIN FUNCTION =================

int main()
{
    ifstream file("input.txt");

    if(!file)
    {
        cout << "Error: input.txt file not found!" << endl;
        return 0;
    }

    string line;
    string code;

    while(getline(file, line))
    {
        code += line + '\n';
    }

    file.close();

    cout << "========== TOKEN OUTPUT ==========" << endl;
    cout << endl;

    tokenize(code);

    cout << endl;
    cout << "========== END ==========" << endl;

    return 0;
}
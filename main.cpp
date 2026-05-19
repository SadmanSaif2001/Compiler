#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool validChar(char c)
{
    if ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') ||
        c == '_')
    {
        return true;
    }
    return false;
}
bool isKeyword(string text)
{
    string keywords[] = {
        "int", "float", "char",
        "return", "if", "else",
        "while", "for", "void"
    };

    for (int i = 0; i < 9; i++)
    {
        if (text == keywords[i])
        {
            return true;
        }
    }
    return false;
}
void printToken(string text)
{
    if (isKeyword(text))
    {
        cout << text << " -> Keyword" << endl;
    }
    else if (text[0] >= '0' && text[0] <= '9')
    {
        cout << text << " -> Constant" << endl;
    }

    else
    {
        cout << text << " -> Identifier" << endl;
    }
}
int main()
{
    ifstream inputFile("com.txt");
    if (!inputFile)
    {
        cout << "File not found!" << endl;
        return 0;
    }
    string line;
    while (getline(inputFile, line))
    {
        string current = "";
        for (int i = 0; i < line.length(); i++)
        {
            char ch = line[i];
            if (validChar(ch))
            {
                current += ch;
            }
            else
            {
                if (current != "")
                {
                    printToken(current);
                    current = "";
                }
                if (ch == ' ')
                {
                    continue;
                }
                if (ch == '"')
                {
                    string text = "\"";
                    i++;
                    while (i < line.length() && line[i] != '"')
                    {
                        text += line[i];
                        i++;
                    }
                    text += "\"";
                    cout << text << " -> String" << endl;
                }
                else if (ch == '+' || ch == '-' ||
                         ch == '*' || ch == '/' ||
                         ch == '=')
                {
                    cout << ch << " -> Operator" << endl;
                }
                else
                {
                    cout << ch << " -> Separator" << endl;
                }
            }
        }
        if (current != "")
        {
            printToken(current);
        }
    }
    inputFile.close();
    return 0;
}
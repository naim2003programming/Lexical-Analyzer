#include <bits/stdc++.h>
using namespace std;

// Protita Token ar zonno data
struct Token
{
    string type;
    string lexeme;
    int line;
    int col;
};
//Token ta ki keyword naki na ?
bool isKeyword(string word)
{
    vector<string> keywords =
    {
        // Control flow keywords
        "if", "else", "switch", "case", "default", "for", "while", "do","break", "continue", "return",
        // Declarations & data types
        "int", "float", "double", "char", "void", "bool", "class","struct", "enum", "typedef", "using",
        // Access & modifiers
        "public", "private", "protected", "static", "const", "volatile", "mutable",
        // Concurrency & exception handling
        "async", "await", "throw", "try", "catch", "finally",
        // Modules / imports
        "import", "export", "module", "include", "require"
    };
    for (string k : keywords)
    {
        if (word == k) return true;
    }
    return false;
}

//Line & column update ar function
void updateLineCol(string text, int &line, int &col)
{
    for (char ch : text)
    {
        if (ch == '\n')
        {
            line++;
            col = 1;
        }
        else
        {
            col++;
        }
    }
}

int main()
{
    //File open korlam & data nilam
    ifstream myFile("input.txt");
    if (!myFile)
    {
        cout << "Error: Could not find the input.txt" << endl;
        return 0;
    }
    string input, tempLine;
    while (getline(myFile, tempLine))
    {
        input += tempLine + '\n';
    }
    myFile.close();

    // 1st team(Whitespace, Header, Comments & Quotes)
    regex spacePat(R"(^[ \t\r\n]+)");
    regex includePat(R"(^#include[ \t]*[<"]([^>"]+)[>"])");
    regex singleCommentPat(R"(^//[^\n]*)");
    regex multiCommentPat(R"(^/\*[\s\S]*?\*/)");
    regex stringPat(R"(^"[^"\n]*")");
    regex charPat(R"(^'[^'\n]*')");
    //2nd team(Number, chunk,word & function)
    regex numChunkPat(R"(^([0-9]+(\.[0-9]+)?[eE][+-]?[0-9]+|[0-9][a-zA-Z0-9_.]*))");
    regex wordPat(R"(^[a-zA-Z_][a-zA-Z0-9_]*)");
    regex funcPat(R"(^[a-zA-Z_][a-zA-Z0-9_]*[ \t]*\([^\n)]*\))");
    //3rd team (operator 7 symbol)
    regex relOpPat(R"(^(==|!=|<=|>=|<|>))");
    regex assignOpPat(R"(^(\+=|-=|\*=|/=|%=|=))");
    regex arithOpPat(R"(^(\+\+|--|[+\-*/%]))");
    regex logicOpPat(R"(^(&&|\|\||!))");
    regex symbolPat(R"(^[()\[\]{},;:])");
    //4th team(number,validators,hexa,float aigolo ke nibe)
    regex hexPat(R"(^0[xX][0-9a-fA-F]+$)");
    regex floatPat(R"(^([0-9]+\.[0-9]+([eE][+-]?[0-9]+)?|[0-9]+[eE][+-]?[0-9]+)$)");
    regex octPat(R"(^0[0-7]+$)");
    regex intPat(R"(^(0|[1-9][0-9]*)$)");

    // PART 5(main lop aita aita diye ei ai banda kaj kore)
    vector<Token> tokens;
    int pos = 0;
    int n = input.size();
    int line = 1, col = 1;
    int errorCount = 0;
    while (pos < n)
    {
        string rem = input.substr(pos);
        smatch m;
        string matched = "";
        if (regex_search(rem, m, spacePat))
        {
            matched = m[0];
        }
        else if (regex_search(rem, m, includePat))
        {
            matched = m[0];
            tokens.push_back({"Library File", m[1], line, col});
        }
        else if (regex_search(rem, m, singleCommentPat))
        {
            matched = m[0];
            tokens.push_back({"Comment", matched, line, col});
        }

        else if (regex_search(rem, m, multiCommentPat))
        {
            matched = m[0];
            tokens.push_back({"Comment", matched, line, col});
        }

        else if (regex_search(rem, m, stringPat))
        {
            matched = m[0];
            tokens.push_back({"String Literal", matched, line, col});
        }

        else if (regex_search(rem, m, charPat))
        {
            matched = m[0];
            tokens.push_back({"Character Literal", matched, line, col});
        }

        else if (regex_search(rem, m, numChunkPat))
        {
            matched = m[0];
            if (regex_match(matched, hexPat))
            {
                tokens.push_back({"Number (Hex)", matched, line, col});
            }
            else if (regex_match(matched, floatPat))
            {
                tokens.push_back({"Number (Float)", matched, line, col});
            }
            else if (regex_match(matched, octPat))
            {
                tokens.push_back({"Number (Octal)", matched, line, col});
            }
            else if (regex_match(matched, intPat))
            {
                tokens.push_back({"Number (Integer)", matched, line, col});
            }
            else
            {

                tokens.push_back({"Lexical Error", matched, line, col});
                errorCount++;
            }
        }

        else if (regex_search(rem, m, wordPat))
        {
            string word = m[0];
            matched = word;

            if (word == "true" || word == "false")
            {
                tokens.push_back({"Boolean Literal", word, line, col});
            }
            else if (isKeyword(word))
            {

                tokens.push_back({"Keyword", word, line, col});
            }
            else if (regex_search(rem, m, funcPat))
            {

                matched = m[0];
                tokens.push_back({"Function", matched, line, col});
            }
            else
            {

                tokens.push_back({"Identifier", word, line, col});
            }
        }

        else if (regex_search(rem, m, relOpPat))
        {
            matched = m[0];
            tokens.push_back({"Relational Operator", matched, line, col});
        }
        else if (regex_search(rem, m, assignOpPat))
        {
            matched = m[0];
            tokens.push_back({"Assignment Operator", matched, line, col});
        }
        else if (regex_search(rem, m, arithOpPat))
        {
            matched = m[0];
            tokens.push_back({"Arithmetic Operator", matched, line, col});
        }
        else if (regex_search(rem, m, logicOpPat))
        {
            matched = m[0];
            tokens.push_back({"Logical Operator", matched, line, col});
        }

        else if (regex_search(rem, m, symbolPat))
        {
            matched = m[0];
            tokens.push_back({"Symbol", matched, line, col});
        }

        else
        {

            if (rem[0] == '"' || rem[0] == '\'')
            {
                size_t endLine = rem.find('\n');
                matched = (endLine == string::npos) ? rem : rem.substr(0, endLine);
            }
            else
            {

                matched = string(1, rem[0]);
            }
            tokens.push_back({"Lexical Error", matched, line, col});
            errorCount++;
        }

        updateLineCol(matched, line, col);
        pos += matched.size();
    }

    // PART 6(output show korbo aita diya vai ja ja jomche ta aksathe dekhabo)
    ofstream outFile("output.txt");
    for (Token t : tokens)
    {

        string result = t.type + ": " + t.lexeme +
                        " (line:" + to_string(t.line) +
                        ", col:" + to_string(t.col) + ")";
        outFile << result << endl;
        cout << result << endl;
    }
    outFile << "\nTotal Tokens: " << tokens.size()
            << " | Lexical Errors: " << errorCount << endl;
    outFile.close();

    cout << "\nTotal Tokens: " << tokens.size()
         << " | Lexical Errors: " << errorCount << endl;

    return 0;
}

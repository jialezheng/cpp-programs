#include<iostream>
#include<cctype>
#include"lexanalyzer.h"
#include <unordered_set> 
#include <unordered_map>


/*
* Purpose: Stores all the operators for the lexer to reference
* Relationship:This function populates a list used by tokenizeLine() 
*               and other parsing functions to recognize operators.
* @param: No parameter is needed
* @return: No return is needed
*/
std::string LexicalAnalyzer::categoryTypeToString(LexicalAnalyzer::categoryType type)
{
    switch (type)
    {
    case LexicalAnalyzer::categoryType::KEYWORD: return "KEYWORD";
    case LexicalAnalyzer::categoryType::IDENTIFIER: return "IDENTIFIER";
    case LexicalAnalyzer::categoryType::STRING_LITERAL: return "STRING_LITERAL";
    case LexicalAnalyzer::categoryType::NUMERIC_LITERAL: return "NUMERIC_LITERAL";
    case LexicalAnalyzer::categoryType::ASSIGNMENT_OP: return "ASSIGNMENT_OP";
    case LexicalAnalyzer::categoryType::ARITH_OP: return "ARITH_OP";
    case LexicalAnalyzer::categoryType::LOGICAL_OP: return "LOGICAL_OP";
    case LexicalAnalyzer::categoryType::RELATIONAL_OP: return "RELATIONAL_OP";
    case LexicalAnalyzer::categoryType::LEFT_PAREN: return "LEFT_PAREN";
    case LexicalAnalyzer::categoryType::RIGHT_PAREN: return "RIGHT_PAREN";
    case LexicalAnalyzer::categoryType::COLON: return "COLON";
    case LexicalAnalyzer::categoryType::COMMA: return "COMMA";
    case LexicalAnalyzer::categoryType::COMMENT: return "COMMENT";
    case LexicalAnalyzer::categoryType::INDENT: return "INDENT";
    default: return "UNKNOWN";
    }
}

/*
* Purpose: The map to store keyWords 
* Relationship: 
* @param: No parameter is needed
* @return: No return is needed
*/
std::unordered_set<std::string> keyWords =
{
    "print", "if", "else", "while", "for", "elif"
};

/*
* Purpose: The map to store logical_op
* Relationship: check if input character in the LexicalAnalyzer fall into the list
* @param: No parameter is needed
* @return: No return is needed
*/
std::unordered_set<std::string> logical_op =
{
    "and", "or", "not"
};

/*
* Purpose: The descrutor used at the beginning of the program
* Relationship: When objects is created
* @param: No parameter is needed
* @return: No return is needed
*/
LexicalAnalyzer::LexicalAnalyzer()
{
    std::cout << "Analyzer instance is created!" << std::endl;
}

/*
* Purpose:  
* Relationship:
* @param: No parameter is needed
* @return: No return is needed
*/
void LexicalAnalyzer::analyze(const std::vector<std::string>& programType)
{
    clear(); 
    for (const string& line : programType)
    {   
        auto tokenlizedLine = tokenizeLine(line);
        tokenInfo.push_back(tokenlizedLine);
    }
}


LexicalAnalyzer::tokenLineType LexicalAnalyzer::tokenizeLine(const std::string& line)
{
    tokenLineType TokenLine;
    for (int i = 0; i < line.size(); i++)
    {

        //Assign each character from string to char
        char c = line[i];    
        pairType pair("", categoryType::UNKNOWN);
        
        // ============================================================
        // NUMERIC LITERAL
        // ============================================================
        if (isdigit(c))
        {
            int j = i + 1;                                     
            char c_temp;
            string tempString(1, c); 
            while (j < line.size() && isdigit(line[j]))
            {
                tempString += line[j];
                j++;
            }
            pair = pairType(tempString, categoryType::NUMERIC_LITERAL);
            i = j - 1;
        }

        // ============================================================
        // IDENTIFIER / KEYWORD / LOGICAL
        // ============================================================
        else if (isalpha(c))                                        
        {
            int j = i + 1;
            string tempString(1, c);
            while (j < line.size() && (isalnum(line[j]) || line[j] == '_'))
            {
                tempString += line[j];
                j++;
            }
            i = j - 1;

            if (keyWords.find(tempString) != keyWords.end())
                pair = pairType(tempString, categoryType::KEYWORD);
            else if(logical_op.find(tempString) != logical_op.end())
                pair = pairType(tempString, categoryType::LOGICAL_OP);
            else
                pair = pairType(tempString, categoryType::IDENTIFIER);  
        }

        // ============================================================
        // RELATIONAL OP / ASSIGNMENT / LOGICAL (!)
        // ============================================================
        else if (c == '=' || c == '!' || c == '<' || c == '>')
        {
            //case: ==, !=, <=, >=
            if (i + 1 < line.size() && line[i + 1] == '=')  
            {
                pair = pairType(std::string(1, c) + "=", categoryType::RELATIONAL_OP);
                i++;
            }
            //Case: single one
            else
            {
                //case: !
                if (c == '!')
                {
                    pair = pairType(std::string(1, c), categoryType::LOGICAL_OP);
                }
                //case: <, >
                else if (c != '=')
                {
                    pair = pairType(std::string(1, c), categoryType::RELATIONAL_OP);
                }
                //case: =
                else
                {
                    pair = pairType(std::string(1, c), categoryType::ASSIGNMENT_OP);
                }
            } 
        }

        // ============================================================
        // COMMENT (#...)
        // ============================================================
        else if (c == '#')  
        {
            string comment = line.substr(i);
            pair = pairType(comment, categoryType::COMMENT);
            TokenLine.push_back(pair);
            break;
        }

        // ============================================================
        // STRING LITERAL ('...' or "...")
        // ============================================================
        else if (c == '\'' || c == '\"')
        {
            string tempString = "";
            int j = i + 1;
            while (j < line.size() && line[j] != c)
            {
                tempString += line[j];
                j++;
            }
            if (j >= line.size())
            {
                pair = pairType(tempString, categoryType::UNKNOWN);
                i = j - 1;
            }
            else
            {
                pair = pairType(tempString, categoryType::STRING_LITERAL);
                i = j;
            }
        }

        // ============================================================
        // SINGLE-CHAR TOKENS
        // ============================================================
        else
        {
            switch(c)
            {
            case ' ':
            case '\t':
                continue;

             // add quotation
            case '(':
                pair = pairType("(", categoryType::LEFT_PAREN);
                break;

            case ')':
                pair = pairType(")", categoryType::RIGHT_PAREN);
                break;

            case ':':
                pair = pairType(":", categoryType::COLON);
                break;

            case ',':
                pair = pairType(",", categoryType::COMMA);
                break;

            case '+':
            case '-':
            case '*':
            case '/':
                pair = pairType(std::string(1,c), categoryType::ARITH_OP);
                break;

            default:
                pair = pairType(string(1 , c), categoryType::UNKNOWN);
                break;
            }
        }
        TokenLine.push_back(pair); 
    }
    return TokenLine;
}

void LexicalAnalyzer::showToken()
{
    using namespace std;
    tokenLineType tokenLine;
    pairType pair; 
    cout << "******\tTOKEN INFORMATION\t*****" << endl;
    for (int i = 0; i < tokenInfo.size(); i++)
    {
        tokenLine = tokenInfo[i];
        cout << "Line #" << i + 1 << ": \n";
        for (int j = 0; j < tokenLine.size(); j++)
        {
            pair = tokenLine[j];

            cout << "Token[" << j << "]: " << pair.first << " - " << categoryTypeToString(pair.second) << endl;
        }
        cout << "--------------------------------------------------------------------------------" << endl;
    }
    cout << endl << endl << endl;
}

void LexicalAnalyzer::clear()
{
    tokenInfo.clear(); 
}


LexicalAnalyzer::TokenType LexicalAnalyzer::getTokenInfo()
{
    return tokenInfo;
}
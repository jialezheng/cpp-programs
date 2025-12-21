#include <cctype>
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <stdexcept>
#include <algorithm>
#include "expevaluator.h"

//Non-Class Member Function Declaration:
bool isNumber(const std::string& token);
bool isUnaryOperator(const std::string& token);
bool isBinaryOperator(const std::string& token);
int applyBinaryOperator(int op1, int op2, const std::string& op);
int applyUnaryOperator(int op, const std::string& token);
int getPrecedence(const std::string& inputString);

std::unordered_set<std::string> singleOperators = {
   "*", "/", "%", "+", "-", "<", ">", "=", "!"

};

std::unordered_set<char> ProhibitedOperation = {
    '=', '!', '>', '<'
};


//expEvaluator Class Member Function:
std::vector<std::string> expEvaluator::infixToPostfix(const std::string input)
{
    std::vector<std::string> postfixVect;
    std::vector<std::string> stackfixVect;

    for(size_t i = 0; i < input.size(); i++)
    {

        //**************************************************
        // Case: Space Ignoring
        //**************************************************
        if(isspace((unsigned char)input[i]))
        {
            //skip space
            continue;
        }

        //**************************************************
        // Case: Number (Operands)
        //**************************************************
        if(isdigit((unsigned char)input[i]))                  
        {
            size_t j = i + 1; 
            std::string tempString(1,input[i]);
            while(j < input.size() && isdigit(input[j]))
            {
                tempString += input[j];
                j++;
            }
            postfixVect.push_back(tempString);
            i = j - 1;
        }

        //**************************************************
        // Case: and, or, not
        // OR:   Variable name
        //**************************************************
        else if (isalpha((unsigned char) input[i]) || input[i] == '_')
        {
            size_t j = i + 1;
            std::string tempString(1, input[i]);
            while (j < input.size() && (isalnum(input[j]) || input[j] == '_'))
            {
                tempString += input[j];
                j++;
            }
            i = j - 1;

            // Case: and, or, not
            if (tempString == "and" || tempString == "or" || tempString == "not")
                stackfixVect.push_back(tempString);

            // Case: variable name
            else
                postfixVect.push_back(tempString);
        }

        //**************************************************
        // Case: Left Parenthesis
        //**************************************************
        else if(input[i] == '(' )               
            stackfixVect.push_back(std::string(1,input[i]));

        //**************************************************
        // Case: Right Parenthesis
        //**************************************************
        else if(input[i] == ')')
        {
            while(!stackfixVect.empty() && stackfixVect.back() != "(")
            {
                postfixVect.push_back(stackfixVect.back());
                stackfixVect.pop_back();
            }
            //handle exception for not right parenthesis is found
            if(stackfixVect.empty())
            {
                postfixVect.clear();             //clear the postfixVect because the expression is not valid
                break;
            }
            //pop back the (
            stackfixVect.pop_back();    
            continue;
        }

        //**************************************************
        // Case: Operators
        //**************************************************
        else                                                                            
        {            
            std::string tempString;

            // 1. Case: && and ||
            if ((input[i] == '&' || input[i] == '|') && i + 1 < input.size() && input[i + 1] == input[i])
            {
                tempString = std::string(1, input[i]) + std::string(1, input[i + 1]);
                i++;
            }

            // 2. Case single and multiple operators
            else if (singleOperators.find(std::string(1, input[i])) != singleOperators.end())
            {
                // Case: !=, *=, /=, %=, +=, -=, <=, >=, ==
                if (i + 1 < input.size() && input[i + 1] == '=')
                {
                    tempString = std::string(1, input[i]) + "=";
                    i++;
                }
                // Case: *, /, %, +, -, <, >, =, !  
                else
                    tempString = std::string(1, input[i]);
            }

            // invalid operatos
            else                                                                        
            {
                postfixVect.clear();
                postfixVect.push_back("ERROR");
                return postfixVect;
            }

            // Shunting-yard precedence logic
            if (!tempString.empty())
            {
                while (!stackfixVect.empty() && stackfixVect.back() != "("
                    && getPrecedence(stackfixVect.back()) >= getPrecedence(tempString))
                {
                    postfixVect.push_back(stackfixVect.back());
                    stackfixVect.pop_back();
                }
                stackfixVect.push_back(tempString);
            }
        }
    }

    while(!stackfixVect.empty())
    {
        if (stackfixVect.back() == "(")                     // mismatched parentheses
        {
            postfixVect.clear();
            postfixVect.push_back("ERROR");
            break;
        }
        postfixVect.push_back(stackfixVect.back());
        stackfixVect.pop_back();
    }

    if(postfixVect.empty()) 
        postfixVect.push_back("ERROR");

    for (auto c : postfixVect)
        std::cout << c << " " << std::endl;

    return postfixVect;
}


int expEvaluator::evaluatePost(std::vector<std::string> tokens)
{

    if(tokens.empty() || tokens[0] == "ERROR")
    {
        throw std::runtime_error("Error: Infix To Postfix Conversation is Failed");
    }
    
    std::vector<int> numStack;

    for (const auto& token : tokens)
    {
        // ----------------------------------------------
        // CASE: Number literal
        // ----------------------------------------------
        if (isNumber(token))                                   // function to check if token is number
        {
            numStack.push_back(std::stoi(token));              // convert string to int
        }

        // ----------------------------------------------
        // CASE: Binary operator (Including: +, -, *, /, %, &&, ||, etc)
        // ----------------------------------------------
        else if (isBinaryOperator(token))   
        {
            if (numStack.size() < 2)
            {
                throw std::runtime_error("Insufficient operands for binary operator");
            }

            int operand2 = numStack.back(); 
            numStack.pop_back();
            int operand1 = numStack.back(); 
            numStack.pop_back();

            int result = applyBinaryOperator(operand1, operand2, token);        // function to apply operator
            numStack.push_back(result);
        }


        // ----------------------------------------------
        // CASE: Unary operator
        // ----------------------------------------------
        else if (isUnaryOperator(token))                        
        {
            if (numStack.empty())
            {
                throw std::runtime_error("Insufficient operands for unary operator");
            }

            int operand = numStack.back(); 
            numStack.pop_back();

            int result = applyUnaryOperator(operand, token); // function to apply unary operator
            numStack.push_back(result);
        }

        // ----------------------------------------------
        // CASE: Variable name
        // ----------------------------------------------
        else if (std::isalpha((unsigned char)token[0]) || token[0] == '_')
        {
            auto it = symbolTable.find(token);
            // Case: not able to find the variable name
            if (it == symbolTable.end())
                throw std::runtime_error("Undefined variable: " + token);

            // Convert stored string back to int
            int value = std::stoi(it->second);
            numStack.push_back(value);

        }

        // ----------------------------------------------
        // INVALID TOKEN
        // ----------------------------------------------
        else
        {
            throw std::runtime_error("Invalid token in postfix expression");
        }
    }


    // ----------------------------------------------
    // FINAL CHECK
    // ----------------------------------------------
    if (numStack.size() != 1)
    {
        throw std::runtime_error("Error: more than one value remains in the number stack. Evalutetion is failed");
    }

    return numStack.back();
}



bool isNumber(const std::string& token)
{
    if (token.empty()) return false;
    for (char c : token)
        if (!std::isdigit(c)) return false;
    return true;
}

bool isUnaryOperator(const std::string& token) 
{
    return token == "!" || token == "not";
}

bool isBinaryOperator(const std::string& token) 
{
    static std::unordered_set<std::string> binaryOps = {
        "+", "-", "*", "/", "%", "&&", "||", "<", ">", "<=", ">=", "==", "!=", "and", "or"
    };
    return binaryOps.find(token) != binaryOps.end();
}

int applyBinaryOperator(int op1, int op2, const std::string& op) 
{
    if(op == "+") 
        return op1 + op2;
    if(op == "-") 
        return op1 - op2;
    if(op == "*") 
        return op1 * op2;
    if(op == "/") 
        return op1 / op2;                                       // handle divide by zero
    if(op == "%") 
        return op1 % op2;
    if(op == "&&" || op == "and") 
        return op1 && op2;
    if(op == "||" || op == "or") 
        return op1 || op2;
    if(op == "<") 
        return op1 < op2;
    if(op == ">") 
        return op1 > op2;
    if(op == "<=") 
        return op1 <= op2;
    if(op == ">=") 
        return op1 >= op2;
    if(op == "==") 
        return op1 == op2;
    if(op == "!=") 
        return op1 != op2;
    throw std::runtime_error("Unknown binary operator");
}

int applyUnaryOperator(int op, const std::string& token) 
{
    if(token == "!" || token == "not") 
        return !op;
    throw std::runtime_error("Unknown unary operator");
}

int getPrecedence(const std::string& inputString)
{
    if(inputString == "!" || inputString == "not")
        return 6; 
        
    else if(inputString == "*" || inputString == "/" || inputString == "%")
        return 5;
    
    else if(inputString == "+" || inputString == "-" )
        return 4;
    
    else if(inputString == "<" || inputString == ">" || inputString == "<=" || inputString == ">=")
        return 3;
    
    else if(inputString == "==" || inputString == "!=" )
        return 2;
    
    else if (inputString == "and" || inputString == "&&")
        return 1;
    
    else if (inputString == "or" || inputString == "||")
        return 0;
    else 
        return -99;

}

//get rid off the extra space at the beginning
static inline std::string ltrim(const std::string& s)
{
    size_t i = 0;
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    return s.substr(i);
}

//get rid off the extra space at the end
static inline std::string rtrim(const std::string& s)
{
    if (s.empty()) return s;
    size_t i = s.size();
    while (i > 0 && std::isspace(static_cast<unsigned char>(s[i - 1]))) --i;
    return s.substr(0, i);
}
//return the line wihout extra space before and after the expression
static inline std::string trim(const std::string& s)
{
    return rtrim(ltrim(s));
}


//***********************************************************
// API: input command process from interface
//***********************************************************
void expEvaluator::processExpressionCommand(const std::string& inputLine)
{
    //check whether contains something
    if (inputLine.empty()) 
         return;

    // 1. Detect assignment or expression
    if (isAssignment(inputLine))
    {
        std::pair<std::string, std::string> parts = splitAssignment(inputLine);
        std::string lhs = parts.first;
        std::string rhs = parts.second;
        processAssignment(lhs, rhs);
        return; 
    }

    // 2.Pure Expression (no assignment)
    try
    {
        auto postfix = infixToPostfix(inputLine);
        int value = evaluatePost(postfix);
        std::cout << value << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

}

//***************************************************************
// Fucntion: detect the input line contain assign sign ( = )
//***************************************************************

bool expEvaluator::isAssignment(const std::string& line)
{
    std::string s = trim(line);

    // contain =
    std::size_t eq = s.find('=');
    if (eq == std::string::npos)
        return false;

    // Case: ==
    if (eq + 1 < s.size() && s[eq + 1] == '=')
        return false;
    if (eq > 0 && s[eq - 1] == '=')
        return false;

    char c = s[0];
    if (!std::isalpha(static_cast<unsigned char>(c)) && c != '_')
        return false;

    return true;
}

//*************************************************************************
// Function: separate the inputline into two parts.
// LEFT side: variable name. 
// Right side: values
// ***********************************************************************
std::pair<std::string, std::string> expEvaluator::splitAssignment(const std::string& line)
{
    std::string s = trim(line);
    std::size_t eq = s.find('=');

    std::string lhs = trim(s.substr(0, eq));
    std::string rhs = trim(s.substr(eq + 1));

    // Validate lhs is identifier
    if (lhs.empty())
        throw std::runtime_error("Error: Missing variable name");

    if (!std::isalpha((unsigned char)lhs[0]) && lhs[0] != '_')
        throw std::runtime_error("Error: Invalid variable name");

    for (char c : lhs)
        if (!std::isalnum((unsigned char)c) && c != '_')
            throw std::runtime_error("Error: Invalid characters in variable name");

    if (rhs.empty())
        throw std::runtime_error("Error: Missing right-hand expression");

    return { lhs, rhs };
}

//****************************************************************
// Function: Handle assignment calculation 
//****************************************************************
void expEvaluator::processAssignment(const std::string& lhs, const std::string& rhs)
{
    // Layer 1: Tokenize + Infix→Postfix
    auto postfix = infixToPostfix(rhs);

    if (postfix.empty() || postfix[0] == "ERROR")
        throw std::runtime_error("Error: Invalid expression in assignment");

    // Layer 2: Evaluate (reads existing variables)
    int value = evaluatePost(postfix);

    // Layer 3: Update symbol table
    addSymbolTable(lhs, std::to_string(value));
}



//**************************************************
/// <Functions related to table>
//**************************************************
void expEvaluator::addSymbolTable(const std::string& key, const std::string& value)
{
    symbolTable[key] = value;
}


void expEvaluator::clearSymbolTable()
{
    symbolTable.clear();
}

void expEvaluator::showSymbolTable() const
{
    if (!symbolTable.empty())
    {
        std::cout << "**************** Symbol Table Variables and Values****************" << std::endl;
        for (const auto& pair : symbolTable)
        {
            std::cout << pair.first << " = " << pair.second << std::endl;
        }
    }
    else
    {
        std::cout << "Symbol table is empty" << std::endl;
    }
}



//**************************************************
//Check for whehter exiting variable in the table
//**************************************************
bool expEvaluator::hasVariable(const std::string& name) const
{
    return symbolTable.find(name) != symbolTable.end();
}

//**************************************************
//Return the value for target variable name
//**************************************************
std::string expEvaluator::getVariable(const std::string& name) const
{
    auto it = symbolTable.find(name);
    if (it == symbolTable.end())
        throw std::runtime_error("Undefined variable: " + name);
    return it->second;

}

//**************************************************
//Erase the target varaibel name and its value
//**************************************************
void expEvaluator::removeVariable(const std::string& name)
{
    symbolTable.erase(name);
}

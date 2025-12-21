#include"Interpreter.h"
#include <iostream>
#include <string>
#include <vector>
#include <stack>

std::vector<TokenWrapper> infToPost(const std::vector<LexicalAnalyzer::pairType>& tokens);
int getPrecedence(const TokenWrapper& tok);


//Upload the class to store in the class
void Interpreter::MemberSetup(LexicalAnalyzer* lexA, expEvaluator* expE)
{
	lexAnalysis = lexA;
	expEva = expE;
}


//Upload the pointer to store in the class
void Interpreter::DataSetup(programType* proCode)
{
	programCode = proCode;
}



void Interpreter::Compiler()
{
	std::cout << "Interpreter::Compiler is called successfully" << std::endl; 
	lexAnalysis->analyze(*programCode);
	LexicalAnalyzer::TokenType tokenLines = lexAnalysis->getTokenInfo();

    // Loop through the commands lines 
    for (size_t i = 0; i < tokenLines.size(); i++)
    {
        // Each line in the input commands
        const LexicalAnalyzer::tokenLineType& infixExpr = tokenLines[i];

        std::vector<TokenWrapper> postfixExpr = infToPost(infixExpr);

        executePostfix(postfixExpr);

        compiledLines.push_back(postfixExpr);
    }

    std::cout << "\nCompilation finished.\n";
}


int getPrecedence(const TokenWrapper& tok) {
    if (tok.type == LexicalAnalyzer::categoryType::ARITH_OP) {
        if (tok.value == "*" || tok.value == "/" || tok.value == "%") return 5;
        if (tok.value == "+" || tok.value == "-") return 4;
    }
    if (tok.type == LexicalAnalyzer::categoryType::RELATIONAL_OP) return 3;
    if (tok.type == LexicalAnalyzer::categoryType::LOGICAL_OP) {
        if (tok.value == "and" || tok.value == "&&") return 2;
        if (tok.value == "or" || tok.value == "||") return 1;
        if (tok.value == "not" || tok.value == "!") return 6; // unary
    }
    if (tok.type == LexicalAnalyzer::categoryType::ASSIGNMENT_OP) return 0;
    if (tok.type == LexicalAnalyzer::categoryType::KEYWORD) return 7; // e.g., function call
    return -1;
}

//==============================================================================
//Another version of infix to postfix( work for the code that inlucde keyword
// For example: y = input("Enter value for y: ")
//==========================================================================
std::vector<TokenWrapper> infToPost(const std::vector<LexicalAnalyzer::pairType>& tokens) {
    std::vector<TokenWrapper> output;
    std::vector<TokenWrapper> opStack;

    for (size_t i = 0; i < tokens.size(); ++i) {
        const auto& tok = tokens[i];
        switch (tok.second) 
        {
        case LexicalAnalyzer::categoryType::COMMENT:
            continue;

        case LexicalAnalyzer::categoryType::NUMERIC_LITERAL:
        case LexicalAnalyzer::categoryType::STRING_LITERAL:
        case LexicalAnalyzer::categoryType::IDENTIFIER:
        case LexicalAnalyzer::categoryType::KEYWORD:
            output.push_back(TokenWrapper(tok.first, tok.second));
            break;

        case LexicalAnalyzer::categoryType::LEFT_PAREN:
            // Check if previous token is IDENTIFIER => function call
            if (i > 0 &&
                (tokens[i - 1].second == LexicalAnalyzer::categoryType::IDENTIFIER ||
                    tokens[i - 1].second == LexicalAnalyzer::categoryType::KEYWORD))
            {
                opStack.push_back(TokenWrapper("FUNC_CALL", LexicalAnalyzer::categoryType::KEYWORD));
            }
            opStack.push_back(TokenWrapper(tok.first, tok.second));
            break;

        case LexicalAnalyzer::categoryType::RIGHT_PAREN:
            while (!opStack.empty() && opStack.back().type != LexicalAnalyzer::categoryType::LEFT_PAREN) {
                output.push_back(opStack.back());
                opStack.pop_back();
            }
            if (!opStack.empty() && opStack.back().type == LexicalAnalyzer::categoryType::LEFT_PAREN)
                opStack.pop_back();

            // Handle function call
            if (!opStack.empty() && opStack.back().value == "FUNC_CALL") {
                output.push_back(opStack.back());
                opStack.pop_back();
            }
            break;

        case LexicalAnalyzer::categoryType::COMMA:
            while (!opStack.empty() && opStack.back().type != LexicalAnalyzer::categoryType::LEFT_PAREN) {
                output.push_back(opStack.back());
                opStack.pop_back();
            }
            break;

        case LexicalAnalyzer::categoryType::ARITH_OP:
        case LexicalAnalyzer::categoryType::RELATIONAL_OP:
        case LexicalAnalyzer::categoryType::LOGICAL_OP:
        case LexicalAnalyzer::categoryType::ASSIGNMENT_OP:
            while (!opStack.empty() && opStack.back().type != LexicalAnalyzer::categoryType::LEFT_PAREN &&
                getPrecedence(opStack.back()) >= getPrecedence(TokenWrapper(tok.first, tok.second))) {
                output.push_back(opStack.back());
                opStack.pop_back();
            }
            opStack.push_back(TokenWrapper(tok.first, tok.second));
            break;


        default:
            throw std::runtime_error("Unknown token type in infixToPostfix");
        }
    }

    while (!opStack.empty()) {
        if (opStack.back().type == LexicalAnalyzer::categoryType::LEFT_PAREN)
            throw std::runtime_error("Mismatched parentheses");
        output.push_back(opStack.back());
        opStack.pop_back();
    }

    return output;
}

// Extra helper
static bool is_numeric_string(const std::string& s) {
    if (s.empty()) 
        return false;

    size_t i = 0;

    if (s[0] == '-' && s.size() > 1) 
        i = 1;
    for (; i < s.size(); ++i) 
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) 
            return false;
    return true;
}

static bool is_quoted(const std::string& s) {
    return s.size() >= 2 && ((s.front() == '"' && s.back() == '"') || (s.front() == '\'' && s.back() == '\''));
}

static std::string unquote(const std::string& s) {
    if (is_quoted(s)) return s.substr(1, s.size() - 2);
        return s;
}



/*
PostFix input to executePostfix value: 

Postfix for line 1:

Postfix for line 2: print hello world! FUNC_CALL

Postfix for line 3: x 3 =

Postfix for line 4: print x is equal to:  x FUNC_CALL

Postfix for line 5: y int input Enter value for y:  FUNC_CALL FUNC_CALL =

Postfix for line 6: print Y + 3 is:  y 3 + FUNC_CALL
*/
void Interpreter::executePostfix(const std::vector<TokenWrapper>& postfix)
{
    std::vector<std::string> valStack; // use vector as stack for easy searching
    auto popVal = [&]() -> std::string {
        if (valStack.empty()) throw std::runtime_error("Runtime: value stack underflow");
        std::string v = valStack.back();
        valStack.pop_back();
        return v;
        };

    auto peekIsBuiltin = [](const std::string& s) -> bool 
        {
        return s == "print" || s == "input" || s == "int";
        };

    for (const auto& tk : postfix)
    {
        const std::string& t = tk.value;

        // Case: Function called
        if (t == "FUNC_CALL")
        {
            // pop arguments until we find a builtin function name
            std::vector<std::string> args;
            std::string funcName;
            while (!valStack.empty())
            {
                std::string top = popVal();
                if (peekIsBuiltin(top))
                {
                    funcName = top;
                    break;
                }
                args.push_back(top);
            }
            if (funcName.empty())
                throw std::runtime_error("Runtime: FUNC_CALL without function name");

            std::reverse(args.begin(), args.end()); // now args are in original order

            // Case: print command
            if (funcName == "print")
            {
                for (size_t i = 0; i < args.size(); ++i)
                {
                    std::string a = args[i];

                    // Case: variable
                    if (expEva->hasVariable(a))
                    {
                        std::cout << expEva->getVariable(a);
                    }
                    // Case: quoted string
                    else if (is_quoted(a))
                    {
                        std::cout << unquote(a);
                    }
                    // Case: raw token that might be numeric or bare text
                    else
                    {
                        std::cout << a;
                    }

                    if (i + 1 < args.size()) std::cout << " ";
                }
                std::cout << std::endl;

                // print returns nothing — push placeholder (optional)
                valStack.push_back("0");
            }

            // Case: input command (Include promt user for input)
            else if (funcName == "input")
            {
                std::string prompt;
                if (!args.empty())
                {
                    prompt = args[0];
                    if (expEva->hasVariable(prompt)) 
                        prompt = expEva->getVariable(prompt);
                    if (is_quoted(prompt)) 
                        prompt = unquote(prompt);
                }
                // Print out meesage for user to enter value
                std::cout << prompt;
                std::string userLine;
                std::getline(std::cin, userLine);

                // push the raw string result (no quotes)
                valStack.push_back(userLine);
            }

            // Case: int command
            else if (funcName == "int")
            {
                if (args.empty()) {
                    valStack.push_back("0");
                }
                else {
                    std::string v = args[0];
                    if (expEva->hasVariable(v)) v = expEva->getVariable(v);
                    if (is_quoted(v)) v = unquote(v);

                    try {
                        int n = std::stoi(v);
                        valStack.push_back(std::to_string(n));
                    }
                    catch (...) {
                        // fallback to 0 on bad conversion
                        valStack.push_back("0");
                    }
                }
            }
            // Case: Other invalid commands
            else
            {
                throw std::runtime_error("Runtime: unknown builtin '" + funcName + "'");
            }

            continue;
        }

        // Case: Assignment
        if (t == "=")
        {
            std::string rhs = popVal();
            std::string lhs = popVal(); // variable name

            // if rhs is numeric-like, store directly
            if (is_numeric_string(rhs))
            {
                expEva->addSymbolTable(lhs, rhs);
            }
            else
            {
                // possibly rhs is result of nested calls or an expression already reduced to one string
                // Try to evaluate it arithmetically: call infixToPostfix on rhs and evaluatePost
                try 
                {
                    // Calcualte value 
                    auto pf = expEva->infixToPostfix(rhs);
                    if (!pf.empty() && pf[0] != "ERROR")
                    {
                        int val = expEva->evaluatePost(pf);
                        expEva->addSymbolTable(lhs, std::to_string(val));
                    }
                    else {
                        // treat as raw string
                        expEva->addSymbolTable(lhs, rhs);
                    }
                }
                catch (...) {
                    // fallback: store as raw string
                    expEva->addSymbolTable(lhs, rhs);
                }
            }
            // push assigned value as convenience
            if (expEva->hasVariable(lhs))
                valStack.push_back(expEva->getVariable(lhs));
            else
                valStack.push_back("0");
            continue;
        }

        if (tk.type == LexicalAnalyzer::categoryType::ARITH_OP ||
            tk.type == LexicalAnalyzer::categoryType::RELATIONAL_OP ||
            tk.type == LexicalAnalyzer::categoryType::LOGICAL_OP)
        {
            // binary operator
            std::string b = popVal();
            std::string a = popVal();

            // resolve variables
            if (expEva->hasVariable(a)) a = expEva->getVariable(a);
            if (expEva->hasVariable(b)) b = expEva->getVariable(b);

            // build small postfix vector (strings) and call evaluatePost
            std::vector<std::string> small = { a, b, t };
            int res = expEva->evaluatePost(small);
            valStack.push_back(std::to_string(res));
            continue;
        }

        // ---------- UNARY OPERATORS (like not/!) ----------
        if (tk.type == LexicalAnalyzer::categoryType::LOGICAL_OP &&
            (t == "!" || t == "not"))
        {
            std::string a = popVal();
            if (expEva->hasVariable(a)) a = expEva->getVariable(a);
            std::vector<std::string> small = { a, t };
            int res = expEva->evaluatePost(small);
            valStack.push_back(std::to_string(res));
            continue;
        }
        valStack.push_back(t);
    }
}
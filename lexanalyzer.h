#pragma once
#ifndef LEXAHALYZER_H
#define LEXAHALYZER_H

#include<vector>
#include<string>

using namespace std;


class LexicalAnalyzer
{
public:
    enum class categoryType
    {
        KEYWORD,
        IDENTIFIER,
        STRING_LITERAL,
        NUMERIC_LITERAL,
        ASSIGNMENT_OP,
        ARITH_OP,
        LOGICAL_OP,
        RELATIONAL_OP,
        LEFT_PAREN,
        RIGHT_PAREN,
        COLON,
        COMMA,
        COMMENT,
        INDENT,
        UNKNOWN
    };

public:
	typedef vector<vector<pair<string, categoryType>>> tokenType;
	typedef vector<pair<string, categoryType>> tokenLineType;
	typedef pair<string, categoryType> pairType;

private:

	tokenType tokenInfo;


public:
	LexicalAnalyzer();

    using TokenType = tokenType;

	void analyze(const std::vector<std::string>& programType);
	tokenLineType tokenizeLine(const std::string& line);
	void showToken(); 
	void clear();
    TokenType getTokenInfo();
    std::string categoryTypeToString(LexicalAnalyzer::categoryType type);


	
};

#endif 
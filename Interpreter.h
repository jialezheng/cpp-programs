#pragma once

#include "lexanalyzer.h"
#include "expevaluator.h"
#include <vector>


struct TokenWrapper {
	std::string value;
	LexicalAnalyzer::categoryType type;

	TokenWrapper(const std::string& val, LexicalAnalyzer::categoryType t)
		: value(val), type(t) {
	}
};




class Interpreter
{
private:
	//Class Type 
	LexicalAnalyzer* lexAnalysis = nullptr;
	expEvaluator* expEva = nullptr;
	

	//Variable Type
	typedef std::vector<std::string> programType;
	programType* programCode = nullptr;
	std::vector<vector<TokenWrapper>> compiledLines;


public:
	void MemberSetup(LexicalAnalyzer* lexAnalysis, expEvaluator* expEva);
	void DataSetup(programType* programCode);
	void Compiler();
	void executePostfix(const std::vector<TokenWrapper>& postfix);




};


#ifndef INTERFACE_H
#define INTERFACE_H

#include<vector>
#include<string>
#include"lexanalyzer.h"
#include"expevaluator.h"
#include "Interpreter.h"


class Interface
{
private:
	//class Type
	LexicalAnalyzer lexAnalysis;
	expEvaluator expEva;
	Interpreter interp;

	//Variable type
	bool runningStatus;
	typedef std::vector<std::string> programType;
	programType programCode;

	//Functino Type
	void quitProgram();
	void helpUtility();
	void helpCommands(const std::string& command);  //Deal with input command in help utility
	void printCommands();
	void read(const std::string& filename);
	void show();
	void clear();
	void processCommand(const std::string& command);

public:
	Interface();
	void startInterface();

};

#endif 
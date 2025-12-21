#include "Interface.h"
#include "lexanalyzer.h"
#include "expevaluator.h""
#include "Interpreter.h"
#include <iostream>
#include <fstream>
#include <unordered_map>


/*
* Purpose: it is used to store all the descirption about commands in utility. Users can access these by entering either help(command)
*			or command name in the help utility.
*/
std::unordered_map<std::string, std::string> commandText =
{
	{"exit", "It is for quit the current program.\n"},
	{"help", "It is for entering the help utility.\n"},
	{"show", "It is for showing the exiting command in the interface.\n"},
	{"clear", "It is for clear all the existing command in the interface.\n"},
	{"read", "It is for inputing the command from a reading file.\n"},
	{"help()", "It is for entering the help utility.\n"},
	{"show()", "It is for showing the exiting command in the interface.\n"},
	{"clear()", "It is for clear all the existing command in the interface.\n"},
	{"read()", "It is for inputing the command from a reading file.\n"},
	{"exit()", "It is for quit the current program.\n" },
	{"show(tokens)", "This is for showing and explain all the code stored in the file.\n"}
};


/*
* Purpose: It functions as the begging introduction in the interface.
* @param: No parameter is needed
* @return: No return is needed
*/
Interface::Interface()
{
	std::cout << "PySUB Interpreter 1.0 on Windows (Septermber 2025)\n"
		<< "Enter program lines or read(<filename>.py) at command line interface\n"
		<< "Type 'help' for more information or 'exit' to terminate the interface\n";
}


/*
* Purpose: It sets the running Status to false in order to terminate the program
* @param: No parameter is needed
* @return: No return is needed
*/
void Interface::quitProgram()
{
	runningStatus = false;
}

/*
* Purpose: It intends to have inner loop to function as mini program to achieve help utility. In help utiliy, users can acknowledge
			the description of all the commands
* @param: No parameter is needed
* @return: No return is needed
*/
void Interface::helpUtility()
{
	using namespace std;
	bool running = true;
	cout << endl;
	cout << "Welcome to help utility!" << endl;
	cout << "* To exit and return to Interpreter, type 'exit'\n"
		<< "to get a list of commands, type 'commands'\n"
		<< "to get a desciprtion of any command, just type the command the help> prompt\n";
	while (running)		//inner while loop for untility
	{
		cout << "help> ";
		string input;
		getline(cin, input);
		if (input == "exit" || input == "exit()")
			running = false;
		else if (input == "commands")
			printCommands();
		else
			helpCommands(input);	//deal with other commands beside 'exit' and 'commands'
	}
}

/*
* Purpose: It is to print the list of the descrption of all commands
* Relationship: print the descrption in help utility
* @param: No parameter is needed
* @return: No return is needed
*/
void Interface::printCommands()
{
	vector<string> commands;
	vector<string> functionCommands;
	for (const auto& thePair : commandText)
	{
		if (thePair.first.find('(') != std::string::npos)
			functionCommands.push_back(thePair.first);
		else
			commands.push_back(thePair.first);

	}
	std::cout << std::endl << "Below is a list of any command, just type the command at 'help>' prompt\n\n";
	for (string a : commands)
		std::cout << a << "\t";
	std::cout << std::endl << std::endl;
	std::cout << "Note: All commands also can be entered as function.\n\n";
	for (string a : functionCommands)
		std::cout << a << "\t";
	std::cout << std::endl << std::endl;
}


/*
* Purpose: It functions to deal with all the input for description of commands in the help utility
* Relationship: Use parameter 'command' to gain the matched description.
* @param: Correct commands are needed
* @return: No return is needed
*/
void Interface::helpCommands(const std::string& command)
{
	auto iterator = commandText.find(command);		//iterator is created and assigned to the target command location
	if (iterator != commandText.end())				//check if the target command is in the commandText
	{
		std::cout << iterator->second << std::endl; //print out the corresponded description(variable) in unordered map with the matched key
	}
	else
		std::cout << "Invalid command: " << command << std::endl;
}

/*
* Purpose: It functions to read all data from the file that users provided
* @param: Correct file name is needed
* @return: No return is needed
*/
void Interface::read(const std::string& filename)
{
	std::ifstream inputFile(filename);
	if (!inputFile)								//determine whether file is opened
	{
		std::cout << "Error: Can not open the file." << std::endl;
		return;
	}

	programCode.clear();						// clear a new space for new data to store
	std::string line;							//Input all data from the input file line by line
	while (std::getline(inputFile, line))
	{
		programCode.push_back(line);			//load each line into the vector<string>
	}
	std::cout << "Loading data sucessfully!" << std::endl;
}

/*
* Purpose: It functions to show all the existing data stored in the interface
* Relationship: Access the programCode and show all the data in it.
* @param: No parameter is needed
* @return: No return is needed
*/
void Interface::show()
{
	if (programCode.empty())							//Checking is there any data in the interface
		std::cout << "No command found. " << std::endl;
	else
	{
		size_t index = 1;
		for (const std::string& line : programCode)		//Print out all the existing data in the interface
		{
			std::cout << "[" << index++ << "]" << line << std::endl;
		}

	}
	std::cout << std::endl;
}

/*
* Purpose: It functionss to clean all the existing data stored in the interface
* Relationship: Access the programCode and clear them all.
* @param: No parameter is needed
* @return: No return is needed
*/
void Interface::clear()
{
	programCode.clear();							//Clean all the data stored in the interface
	std::cout << "Program cleared.\n" << std::endl;
}


/*
* Purpose: It functions main process of interface
* @param: No parameter is needed
* @return: No return is needed
*/
void Interface::startInterface()
{
	using namespace std;

	runningStatus = true;
	interp.MemberSetup(&lexAnalysis, &expEva);

	//LexicalAnalyzer lexAnalyzer;
	//expEvaluator expEva;
	while (runningStatus)
	{
		string command;
		cout << ">>> ";
		getline(cin, command);					//Users entered the command on the interface
		if (command.empty())					//pass all the '' that users enter
			continue;
		processCommand(command);				//Pass the command user enter to the member taht takes the command
	}

	cout << "Interface is terminated successfully." << endl;
}

/*
* Purpose: It functions to deal with all the input commands users entered in the interface
* @param: Command line is needed by users
* Relationship: Each command will lead to corresponded member function.
* @return: No return is needed
*/
void Interface::processCommand(const std::string& command)
{
	//Track for the valid command
	if (command == "exit" || command == "exit()")						//command: quit program
		quitProgram();
	else if (command == "help" || command == "help()")					// command: enter the help utility
		helpUtility();
	else if (command.rfind("help(", 0) == 0 && command.back() == ')')	// check for the case of help(command)
	{
		std::string targetCommand = command.substr(5, command.size() - 6);
		helpCommands(targetCommand);
	}
	else if (command == "show" || command == "show()")					//command: show all existing code
		show();
	else if (command == "show(tokens)")
	{
		if (!programCode.empty())
		{
			lexAnalysis.analyze(programCode);
			lexAnalysis.showToken();
		}
		else
			std::cout << "No token command is found.\n";
	}
	else if (command == "show(variables)")
	{
		expEva.showSymbolTable();
	}

	else if (command == "clear" || command == "clear()")				//command: clear all existing code
		clear();
	else if (command == "clear(variables)")
		expEva.clearSymbolTable();
	else if (command == "run")
	{
		if (programCode.empty())
			std::cout << "Error: No input file found!" << std::endl;
		else
		{
			//upload the current data
			interp.DataSetup(&programCode);
			//compile the file code
			interp.Compiler();
		}
	}

	else if (command.rfind("read(", 0) == 0)							//command: read data from the input file
	{
		auto start = command.find("(");
		auto end = command.find(")");
		if (start != std::string::npos && end != std::string::npos && end > start + 1)
		{
			std::string filename = command.substr(start + 1, end - start - 1);
			read(filename);
		}
	}
	else																//Take care the case of other input command
	{
		expEva.processExpressionCommand(command);
	}
}




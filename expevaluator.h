#ifndef EXPEVALUATOR_H
#define EXPEVALUATOR_H

#include<map>
#include<string>
#include<vector>


class expEvaluator
{
    private:
        typedef std::map<std::string, std::string> symbolTableType;
        symbolTableType symbolTable;


    public:
        std::vector<std::string> infixToPostfix(const std::string input);
        int evaluatePost(std::vector<std::string> token);
        void clearSymbolTable();
        void addSymbolTable(const std::string& key, const std::string& value);
        void showSymbolTable() const;
        void processExpressionCommand(const std::string& inputLine);
        bool hasVariable(const std::string &name) const;                     // true if exists
        std::string getVariable(const std::string &name) const;              // returns value or throws
        void removeVariable(const std::string &name);                        // erase if exists
        bool isAssignment(const std::string& line);
        std::pair<std::string, std::string> splitAssignment(const std::string& line);
        void processAssignment(const std::string& lhs, const std::string& rhs);
           
};


#endif 
#include <iostream>
#include <string>
#include <vector>
#include "core/lexer.h"
#include "core/parser.h"
#include "runtime/interpreter.h"

void run(const std::string& source) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();

    // For now, just print tokens if debug needed, but we pass to parser
    Parser parser(tokens);
    std::vector<std::unique_ptr<Stmt>> statements = parser.parse();

    Interpreter interpreter;
    interpreter.interpret(statements);
}

void repl() {
    std::cout << "Merry Christmas! Welcome to the Jingle REPL (v1.0)" << std::endl;
    std::cout << "Type 'exit' to leave the workshop." << std::endl;

    std::string line;
    while (true) {
        std::cout << "jingle> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit") break;

        run(line);
    }
}

#include <fstream>
#include <sstream>

// ... run and repl functions ...

int main(int argc, char* argv[]) {
    if (argc == 1) {
        repl();
    } else if (argc == 2) {
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "Could not open file: " << argv[1] << std::endl;
            return 1;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        run(buffer.str());
    } else {
        std::cout << "Usage: jingle [script]" << std::endl;
    }
    return 0;
}

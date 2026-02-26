#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

int argc; // As requested by user

int main(int _argc, char** argv) {
    argc = _argc;
       // include io library
       // include string library 

        if (argc < 2) {
            std::cout << "Usage: wiw [command] [arguments]\n";
            std::cout << "available cmds: init, append, list, help, delete\n";
            return 0;
        }
    
    std::string cmd = argv[1];

    
     if (cmd == "init") {
        std::ofstream file("Wiwfile");
        file.close();
        std::cout << "Initialized Wiwfile\n";
     }
    
     if (cmd == "append") {
        if (argc < 3) {
            std::cout << "Usage: wiw append [text]\n";
        } else {
            std::ofstream file("Wiwfile", std::ios::app);
            file << argv[2] << "\n";
            file.close();
            std::cout << "Appended.\n";
        }
     }

     if (cmd == "list") {
        std::ifstream file("Wiwfile");
        if (!file.is_open()) {
            std::cout << "No Wiwfile found. Run 'wiw init' first.\n";
        } else {
            std::string line;
            while (std::getline(file, line)) {
                std::cout << line << "\n";
            }
            file.close();
        }
     }

     if (cmd == "help") {
        std::cout << "Wiw is a simple CLI tool to remember things for you.\n";
        std::cout << "Commands:\n";
        std::cout << "init - creates a Wiwfile in the current directory\n";
        std::cout << "append [text] - appends text to the Wiwfile\n";
        std::cout << "list - lists all the contents of the Wiwfile\n";
        std::cout << "help - shows this help message\n";
     }
    
     if (cmd == "delete") {
        if (argc < 3) {
            std::cout << "Usage: wiw delete [line_number]\n";
        } else {
            int numberOfLineToBeDeleted = std::atoi(argv[2]);

            std::ifstream file("Wiwfile");
            if (!file.is_open()) {
                std::cout << "No Wiwfile found. Run 'wiw init' first.\n";
            } else {
                std::vector<std::string> lines;
                std::string line;
                while (std::getline(file, line)) {
                    lines.push_back(line);
                }
                file.close();

                if (numberOfLineToBeDeleted < 1 || numberOfLineToBeDeleted > (int)lines.size()) {
                    std::cout << "Invalid line number.\n";
                } else {
                    lines.erase(lines.begin() + (numberOfLineToBeDeleted - 1));
                    std::ofstream out("Wiwfile");
                    for (auto& l : lines) out << l << "\n";
                    out.close();
                    std::cout << "Line deleted.\n";
                }
            }
        }
     }

    

    return 0;
}

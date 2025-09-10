#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "MockOS Debugger (mdbg) v1.0\n";
    std::cout << "Usage: mdbg <program> [options]\n\n";
    
    if (argc < 2) {
        std::cout << "Error: No program specified\n";
        std::cout << "Options:\n";
        std::cout << "  -b <addr>    Set breakpoint\n";
        std::cout << "  -s           Step mode\n";
        std::cout << "  -m           Memory viewer\n";
        return 1;
    }
    
    std::string program = argv[1];
    std::cout << "Debugging: " << program << "\n";
    std::cout << "Note: This is a placeholder implementation\n";
    
    return 0;
}

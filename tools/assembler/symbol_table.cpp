// Symbol table implementation
#include <string>
#include <unordered_map>
#include <cstdint>

class SymbolTable {
private:
    std::unordered_map<std::string, uint64_t> symbols;
    
public:
    void add(const std::string& name, uint64_t address) {
        symbols[name] = address;
    }
    
    bool lookup(const std::string& name, uint64_t& address) {
        auto it = symbols.find(name);
        if (it != symbols.end()) {
            address = it->second;
            return true;
        }
        return false;
    }
};

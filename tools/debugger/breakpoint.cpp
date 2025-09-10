// Breakpoint implementation
#include <cstdint>

class Breakpoint {
private:
    uint64_t address;
    bool enabled;
    
public:
    Breakpoint(uint64_t addr) : address(addr), enabled(true) {}
};

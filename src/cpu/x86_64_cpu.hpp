#pragma once

#include <cstdint>
#include <vector>
#include <array>
#include <memory>

namespace MockOS {

// x86-64 Register structure
struct Registers {
    // General purpose registers (64-bit)
    uint64_t rax, rbx, rcx, rdx;
    uint64_t rsi, rdi, rbp, rsp;
    uint64_t r8, r9, r10, r11, r12, r13, r14, r15;
    
    // Instruction pointer and flags
    uint64_t rip;
    uint64_t rflags;
    
    // Segment registers
    uint16_t cs, ds, es, fs, gs, ss;
    
    // Control registers
    uint64_t cr0, cr2, cr3, cr4, cr8;
    
    // Debug registers
    uint64_t dr0, dr1, dr2, dr3, dr6, dr7;
    
    // Model specific registers
    uint64_t efer;
};

// CPU Flags
enum class CPUFlags : uint64_t {
    CARRY = 1 << 0,
    PARITY = 1 << 2,
    AUXILIARY = 1 << 4,
    ZERO = 1 << 6,
    SIGN = 1 << 7,
    TRAP = 1 << 8,
    INTERRUPT = 1 << 9,
    DIRECTION = 1 << 10,
    OVERFLOW = 1 << 11
};

// CPU Operating modes
enum class CPUMode {
    REAL,
    PROTECTED,
    LONG
};

// Instruction structure
struct Instruction {
    uint8_t opcode;
    uint8_t modrm;
    uint8_t sib;
    uint64_t displacement;
    uint64_t immediate;
    bool has_modrm = false;
    bool has_sib = false;
    bool has_displacement = false;
    bool has_immediate = false;
    uint8_t operand_size = 8; // Default to 64-bit
};

class X86_64_CPU {
public:
    explicit X86_64_CPU(int core_count = 1);
    ~X86_64_CPU() = default;
    
    // Core execution methods
    void reset();
    void step();
    void run();
    void halt();
    
    // Register access
    uint64_t get_register(const std::string& reg_name) const;
    void set_register(const std::string& reg_name, uint64_t value);
    
    // Memory interface
    void set_memory_interface(class MemoryManager* memory);
    
    // Instruction execution
    bool execute_instruction(const Instruction& instr);
    
    // Interrupt handling
    void trigger_interrupt(uint8_t interrupt_number);
    void set_interrupt_handler(uint8_t interrupt_number, uint64_t handler_address);
    
    // CPU state
    CPUMode get_mode() const { return mode_; }
    void set_mode(CPUMode mode) { mode_ = mode; }
    
    bool is_halted() const { return halted_; }
    void set_halted(bool halted) { halted_ = halted; }
    
    // Debug support
    void dump_registers() const;
    void set_breakpoint(uint64_t address);
    void remove_breakpoint(uint64_t address);
    
private:
    Registers registers_;
    CPUMode mode_;
    bool halted_;
    int core_count_;
    
    class MemoryManager* memory_;
    
    // Instruction decoding and execution
    Instruction decode_instruction(uint64_t address);
    uint8_t fetch_byte();
    uint16_t fetch_word();
    uint32_t fetch_dword();
    uint64_t fetch_qword();
    
    // ALU operations
    void alu_add(uint64_t& dest, uint64_t src);
    void alu_sub(uint64_t& dest, uint64_t src);
    void alu_mul(uint64_t& dest, uint64_t src);
    void alu_div(uint64_t& dest, uint64_t src);
    void alu_and(uint64_t& dest, uint64_t src);
    void alu_or(uint64_t& dest, uint64_t src);
    void alu_xor(uint64_t& dest, uint64_t src);
    void alu_not(uint64_t& dest);
    void alu_shl(uint64_t& dest, uint8_t count);
    void alu_shr(uint64_t& dest, uint8_t count);
    
    // Flag operations
    void update_flags(uint64_t result, bool carry = false, bool overflow = false);
    bool get_flag(CPUFlags flag) const;
    void set_flag(CPUFlags flag, bool value);
    
    // Interrupt handling
    std::array<uint64_t, 256> interrupt_table_;
    void handle_interrupt(uint8_t interrupt_number);
    
    // Debug support
    std::vector<uint64_t> breakpoints_;
    bool check_breakpoint(uint64_t address) const;
};

} // namespace MockOS

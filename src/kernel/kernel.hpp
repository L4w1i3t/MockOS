#pragma once

#include <memory>
#include <vector>
#include <queue>
#include <unordered_map>
#include <string>
#include <functional>
#include <array>
#include "cpu/x86_64_cpu.hpp"

namespace MockOS {

// Forward declarations
class MemoryManager;
class VFS;
class Process;

// System call numbers
enum class SystemCall : uint64_t {
    EXIT = 1,
    FORK = 2,
    READ = 3,
    WRITE = 4,
    OPEN = 5,
    CLOSE = 6,
    EXECVE = 11,
    MMAP = 9,
    MUNMAP = 11,
    GETPID = 20,
    SLEEP = 35
};

// Process states
enum class ProcessState {
    READY,
    RUNNING,
    BLOCKED,
    TERMINATED
};

// Process priority levels
enum class ProcessPriority {
    IDLE = 0,
    LOW = 1,
    NORMAL = 2,
    HIGH = 3,
    REALTIME = 4
};

class Kernel {
public:
    Kernel(X86_64_CPU* cpu, MemoryManager* memory, VFS* filesystem);
    ~Kernel();
    
    // Boot and initialization
    void boot();
    void boot_from_file(const std::string& boot_file);
    void shutdown();
    
    // Main execution
    void run();
    void schedule();
    
    // Process management
    uint32_t create_process(const std::string& executable_path, 
                           const std::vector<std::string>& args = {},
                           ProcessPriority priority = ProcessPriority::NORMAL);
    bool terminate_process(uint32_t pid);
    Process* get_current_process() const { return current_process_; }
    Process* get_process(uint32_t pid) const;
    
    // System call interface
    uint64_t handle_system_call(SystemCall syscall, uint64_t arg1 = 0, uint64_t arg2 = 0, 
                               uint64_t arg3 = 0, uint64_t arg4 = 0, uint64_t arg5 = 0);
    
    // Interrupt handling
    void register_interrupt_handler(uint8_t interrupt_number, 
                                   std::function<void(uint8_t)> handler);
    void handle_interrupt(uint8_t interrupt_number);
    
    // Timer and scheduling
    void timer_tick();
    void set_timer_frequency(uint32_t frequency);
    
    // Memory management integration
    void* allocate_kernel_memory(size_t size);
    void free_kernel_memory(void* address, size_t size);
    
    // Device management
    void register_device_driver(const std::string& device_name, 
                               std::shared_ptr<class DeviceDriver> driver);
    
    // Debug and monitoring
    void dump_process_list() const;
    void dump_system_state() const;
    
private:
    // Core components
    X86_64_CPU* cpu_;
    MemoryManager* memory_;
    VFS* filesystem_;
    
    // Process management
    std::unordered_map<uint32_t, std::unique_ptr<Process>> processes_;
    std::queue<Process*> ready_queue_;
    Process* current_process_;
    uint32_t next_pid_;
    
    // Scheduling
    void context_switch(Process* from, Process* to);
    Process* select_next_process();
    void round_robin_schedule();
    
    // System call handlers
    uint64_t sys_exit(uint64_t exit_code);
    uint64_t sys_fork();
    uint64_t sys_read(uint64_t fd, uint64_t buffer, uint64_t count);
    uint64_t sys_write(uint64_t fd, uint64_t buffer, uint64_t count);
    uint64_t sys_open(uint64_t path, uint64_t flags);
    uint64_t sys_close(uint64_t fd);
    uint64_t sys_execve(uint64_t path, uint64_t argv, uint64_t envp);
    uint64_t sys_mmap(uint64_t addr, uint64_t length, uint64_t prot, uint64_t flags);
    uint64_t sys_munmap(uint64_t addr, uint64_t length);
    uint64_t sys_getpid();
    uint64_t sys_sleep(uint64_t seconds);
    
    // Interrupt handlers
    std::array<std::function<void(uint8_t)>, 256> interrupt_handlers_;
    void default_interrupt_handler(uint8_t interrupt_number);
    
    // Timer management
    uint64_t system_ticks_;
    uint32_t timer_frequency_;
    
    // Device drivers
    std::unordered_map<std::string, std::shared_ptr<class DeviceDriver>> device_drivers_;
    
    // Kernel state
    bool running_;
    bool initialized_;
    
    // Boot process
    void initialize_interrupts();
    void initialize_timer();
    void initialize_devices();
    void load_init_process();
};

// Process Control Block
class Process {
public:
    Process(uint32_t pid, const std::string& name, ProcessPriority priority = ProcessPriority::NORMAL);
    ~Process();
    
    // Process identification
    uint32_t get_pid() const { return pid_; }
    const std::string& get_name() const { return name_; }
    
    // Process state
    ProcessState get_state() const { return state_; }
    void set_state(ProcessState state) { state_ = state; }
    
    ProcessPriority get_priority() const { return priority_; }
    void set_priority(ProcessPriority priority) { priority_ = priority; }
    
    // CPU context
    void save_context(const struct Registers& registers);
    void restore_context(struct Registers& registers) const;
    
    // Memory management
    uint64_t get_page_directory() const { return page_directory_; }
    void set_page_directory(uint64_t page_directory) { page_directory_ = page_directory; }
    
    // File descriptors
    int allocate_fd();
    void close_fd(int fd);
    bool is_fd_valid(int fd) const;
    
    // Process statistics
    uint64_t get_cpu_time() const { return cpu_time_; }
    void add_cpu_time(uint64_t time) { cpu_time_ += time; }
    
private:
    uint32_t pid_;
    std::string name_;
    ProcessState state_;
    ProcessPriority priority_;
    
    // CPU context
    struct Registers saved_registers_;
    
    // Memory management
    uint64_t page_directory_;
    
    // File descriptors
    std::vector<bool> file_descriptors_;
    
    // Statistics
    uint64_t cpu_time_;
    uint64_t creation_time_;
};

} // namespace MockOS

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

#include "cpu/x86_64_cpu.hpp"
#include "memory/memory_manager.hpp"
#include "kernel/kernel.hpp"
#include "filesystem/vfs.hpp"
#include "ui/terminal.hpp"

void print_banner() {
    std::cout << R"(
    __  __            _     ____   _____ 
   |  \/  | ___   ___| | __|  _ \ / ____|
   | |\/| |/ _ \ / __| |/ /| | | | (___  
   | |  | | (_) | (__|   < | |_| |\___ \
   |_|  |_|\___/ \___|_|\_\|____/ |____/ 
                                        
   x86-64 Operating System Simulator    
   Version 1.0.0                        
    )" << std::endl;
}

void print_usage(const std::string& program_name) {
    std::cout << "Usage: " << program_name << " [options]\n"
              << "Options:\n"
              << "  -h, --help          Show this help message\n"
              << "  -v, --version       Show version information\n"
              << "  -d, --debug         Enable debug mode\n"
              << "  -m, --memory SIZE   Set memory size in MB (default: 1024)\n"
              << "  -c, --cpu-cores N   Set number of CPU cores (default: 1)\n"
              << "  --no-ui            Run without UI (headless mode)\n"
              << "  --boot FILENAME    Boot from specified file\n"
              << std::endl;
}

struct Config {
    bool debug_mode = false;
    bool headless = false;
    size_t memory_size_mb = 1024;
    int cpu_cores = 1;
    std::string boot_file;
};

Config parse_arguments(int argc, char* argv[]) {
    Config config;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            print_usage(argv[0]);
            exit(0);
        } else if (arg == "-v" || arg == "--version") {
            std::cout << "MockOS Version 1.0.0\n";
            exit(0);
        } else if (arg == "-d" || arg == "--debug") {
            config.debug_mode = true;
        } else if (arg == "--no-ui") {
            config.headless = true;
        } else if (arg == "-m" || arg == "--memory") {
            if (i + 1 < argc) {
                config.memory_size_mb = std::stoul(argv[++i]);
            }
        } else if (arg == "-c" || arg == "--cpu-cores") {
            if (i + 1 < argc) {
                config.cpu_cores = std::stoi(argv[++i]);
            }
        } else if (arg == "--boot") {
            if (i + 1 < argc) {
                config.boot_file = argv[++i];
            }
        }
    }
    
    return config;
}

int main(int argc, char* argv[]) {
    try {
        print_banner();
        
        Config config = parse_arguments(argc, argv);
        
        if (config.debug_mode) {
            std::cout << "Debug mode enabled\n";
        }
        
        std::cout << "Initializing MockOS...\n";
        std::cout << "Memory: " << config.memory_size_mb << " MB\n";
        std::cout << "CPU Cores: " << config.cpu_cores << "\n";
        
        // Initialize core components
        auto memory_manager = std::make_unique<MockOS::MemoryManager>(config.memory_size_mb * 1024 * 1024);
        auto cpu = std::make_unique<MockOS::X86_64_CPU>(config.cpu_cores);
        auto vfs = std::make_unique<MockOS::VFS>();
        auto kernel = std::make_unique<MockOS::Kernel>(cpu.get(), memory_manager.get(), vfs.get());
        
        std::cout << "Core components initialized.\n";
        
        // Initialize UI if not headless
        std::unique_ptr<MockOS::Terminal> terminal;
        if (!config.headless) {
            terminal = std::make_unique<MockOS::Terminal>();
            std::cout << "UI initialized.\n";
        }
        
        // Boot sequence
        if (!config.boot_file.empty()) {
            std::cout << "Booting from: " << config.boot_file << "\n";
            kernel->boot_from_file(config.boot_file);
        } else {
            std::cout << "Starting default boot sequence...\n";
            kernel->boot();
        }
        
        // Main execution loop
        std::cout << "MockOS is running. Type 'help' for commands or 'exit' to quit.\n";
        
        if (terminal) {
            terminal->run();  // Interactive mode
        } else {
            // Headless mode - run kernel main loop
            std::cout << "Running in headless mode. Press Ctrl+C to exit.\n";
            kernel->run();
        }
        
        std::cout << "MockOS shutting down...\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

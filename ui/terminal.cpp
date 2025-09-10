#include "ui/terminal.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace MockOS {

Terminal::Terminal() 
    : running_(false)
    , prompt_("MockOS> ")
    , current_directory_("/")
    , history_index_(0) {
    
    initialize_builtin_commands();
    
    // Set up environment
    set_environment_variable("PATH", "/bin:/usr/bin");
    set_environment_variable("HOME", "/home/user");
    set_environment_variable("USER", "user");
    set_environment_variable("OS", "MockOS");
    
    std::cout << "Terminal initialized" << std::endl;
}

Terminal::~Terminal() = default;

void Terminal::run() {
    running_ = true;
    
    println("Welcome to MockOS Terminal", TerminalColor::BRIGHT_GREEN);
    println("Type 'help' for available commands or 'exit' to quit.", TerminalColor::CYAN);
    
    while (running_) {
        print_prompt();
        
        std::string input = read_line();
        if (input.empty()) {
            continue;
        }
        
        add_to_history(input);
        
        Command cmd = parse_command(input);
        execute_command(cmd);
    }
}

void Terminal::stop() {
    running_ = false;
}

void Terminal::print(const std::string& text, TerminalColor color) {
    set_text_color(color);
    std::cout << text;
    reset_text_formatting();
}

void Terminal::println(const std::string& text, TerminalColor color) {
    print(text + "\n", color);
}

void Terminal::print_error(const std::string& error) {
    println("Error: " + error, TerminalColor::BRIGHT_RED);
}

void Terminal::print_warning(const std::string& warning) {
    println("Warning: " + warning, TerminalColor::BRIGHT_YELLOW);
}

void Terminal::print_info(const std::string& info) {
    println("Info: " + info, TerminalColor::BRIGHT_CYAN);
}

std::string Terminal::read_line() {
    std::string line;
    std::getline(std::cin, line);
    return line;
}

Command Terminal::parse_command(const std::string& input) {
    Command cmd;
    cmd.full_line = input;
    
    std::istringstream iss(input);
    std::string token;
    
    if (iss >> token) {
        cmd.name = token;
        
        while (iss >> token) {
            cmd.args.push_back(token);
        }
    }
    
    return cmd;
}

bool Terminal::execute_command(const Command& cmd) {
    if (cmd.name.empty()) {
        return false;
    }
    
    auto it = builtin_commands_.find(cmd.name);
    if (it != builtin_commands_.end()) {
        try {
            it->second(cmd.args);
            return true;
        } catch (const std::exception& e) {
            print_error(std::string("Command failed: ") + e.what());
            return false;
        }
    }
    
    print_error("Unknown command: " + cmd.name + ". Type 'help' for available commands.");
    return false;
}

void Terminal::initialize_builtin_commands() {
    register_command("help", [this](const std::vector<std::string>& args) { cmd_help(args); },
                    "Show available commands");
    register_command("exit", [this](const std::vector<std::string>& args) { cmd_exit(args); },
                    "Exit the terminal");
    register_command("clear", [this](const std::vector<std::string>& args) { cmd_clear(args); },
                    "Clear the terminal screen");
    register_command("echo", [this](const std::vector<std::string>& args) { cmd_echo(args); },
                    "Print text to the terminal");
    register_command("pwd", [this](const std::vector<std::string>& args) { cmd_pwd(args); },
                    "Print current working directory");
    register_command("ls", [this](const std::vector<std::string>& args) { cmd_ls(args); },
                    "List directory contents");
    register_command("env", [this](const std::vector<std::string>& args) { cmd_env(args); },
                    "Show environment variables");
    register_command("history", [this](const std::vector<std::string>& args) { cmd_history(args); },
                    "Show command history");
    register_command("uname", [this](const std::vector<std::string>& args) { cmd_uname(args); },
                    "Show system information");
    
    // Window management commands
    register_command("maximize", [this](const std::vector<std::string>& args) { cmd_maximize(args); },
                    "Maximize the MockOS window");
    register_command("minimize", [this](const std::vector<std::string>& args) { cmd_minimize(args); },
                    "Minimize the MockOS window");
    register_command("restore", [this](const std::vector<std::string>& args) { cmd_restore(args); },
                    "Restore the MockOS window to normal size");
    register_command("fullscreen", [this](const std::vector<std::string>& args) { cmd_fullscreen(args); },
                    "Toggle fullscreen mode");
    register_command("window", [this](const std::vector<std::string>& args) { cmd_window(args); },
                    "Window management commands (status, borderless, position)");
}

void Terminal::register_command(const std::string& name, 
                               std::function<void(const std::vector<std::string>&)> handler,
                               const std::string& description) {
    builtin_commands_[name] = handler;
    if (!description.empty()) {
        command_descriptions_[name] = description;
    }
}

void Terminal::cmd_help(const std::vector<std::string>& args) {
    if (args.empty()) {
        println("Available commands:", TerminalColor::BRIGHT_WHITE);
        
        for (const auto& [name, handler] : builtin_commands_) {
            auto desc_it = command_descriptions_.find(name);
            std::string description = (desc_it != command_descriptions_.end()) ? desc_it->second : "No description";
            
            print("  " + name, TerminalColor::BRIGHT_CYAN);
            println(" - " + description);
        }
    } else {
        const std::string& cmd_name = args[0];
        auto desc_it = command_descriptions_.find(cmd_name);
        if (desc_it != command_descriptions_.end()) {
            println(cmd_name + " - " + desc_it->second, TerminalColor::BRIGHT_WHITE);
        } else {
            print_error("No help available for command: " + cmd_name);
        }
    }
}

void Terminal::cmd_exit(const std::vector<std::string>& args) {
    (void)args; // Suppress unused parameter warning
    println("Goodbye!", TerminalColor::BRIGHT_GREEN);
    stop();
}

void Terminal::cmd_clear(const std::vector<std::string>& args) {
    (void)args; // Suppress unused parameter warning
    clear_screen();
}

void Terminal::cmd_echo(const std::vector<std::string>& args) {
    for (size_t i = 0; i < args.size(); ++i) {
        if (i > 0) std::cout << " ";
        std::cout << args[i];
    }
    std::cout << std::endl;
}

void Terminal::cmd_pwd(const std::vector<std::string>& args) {
    (void)args; // Suppress unused parameter warning
    println(current_directory_);
}

void Terminal::cmd_ls(const std::vector<std::string>& args) {
    (void)args; // Suppress unused parameter warning
    // Placeholder implementation
    println("bin/  dev/  etc/  home/  tmp/  usr/  var/", TerminalColor::BRIGHT_BLUE);
}

void Terminal::cmd_env(const std::vector<std::string>& args) {
    (void)args; // Suppress unused parameter warning
    for (const auto& [name, value] : environment_) {
        println(name + "=" + value);
    }
}

void Terminal::cmd_history(const std::vector<std::string>& args) {
    (void)args; // Suppress unused parameter warning
    for (size_t i = 0; i < command_history_.size(); ++i) {
        println(std::to_string(i + 1) + "  " + command_history_[i]);
    }
}

void Terminal::cmd_uname(const std::vector<std::string>& args) {
    (void)args; // Suppress unused parameter warning
    println("MockOS x86_64", TerminalColor::BRIGHT_GREEN);
}

void Terminal::print_prompt() {
    print(prompt_, TerminalColor::BRIGHT_GREEN);
}

void Terminal::clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Terminal::add_to_history(const std::string& command) {
    command_history_.push_back(command);
}

void Terminal::set_environment_variable(const std::string& name, const std::string& value) {
    environment_[name] = value;
}

std::string Terminal::get_environment_variable(const std::string& name) const {
    auto it = environment_.find(name);
    return (it != environment_.end()) ? it->second : "";
}

void Terminal::set_text_color(TerminalColor color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, static_cast<WORD>(color));
#else
    // ANSI color codes for Unix-like systems
    int ansi_color = static_cast<int>(color);
    if (ansi_color >= 8) {
        std::cout << "\033[1;3" << (ansi_color - 8) << "m"; // Bright colors
    } else {
        std::cout << "\033[0;3" << ansi_color << "m"; // Normal colors
    }
#endif
}

void Terminal::reset_text_formatting() {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
#else
    std::cout << "\033[0m";
#endif
}

} // namespace MockOS

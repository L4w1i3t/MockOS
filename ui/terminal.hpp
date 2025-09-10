#pragma once

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <unordered_map>

namespace MockOS {

// Forward declarations
class Kernel;

// Terminal command structure
struct Command {
    std::string name;
    std::vector<std::string> args;
    std::string full_line;
};

// Terminal colors
enum class TerminalColor {
    BLACK = 0,
    RED = 1,
    GREEN = 2,
    YELLOW = 3,
    BLUE = 4,
    MAGENTA = 5,
    CYAN = 6,
    WHITE = 7,
    BRIGHT_BLACK = 8,
    BRIGHT_RED = 9,
    BRIGHT_GREEN = 10,
    BRIGHT_YELLOW = 11,
    BRIGHT_BLUE = 12,
    BRIGHT_MAGENTA = 13,
    BRIGHT_CYAN = 14,
    BRIGHT_WHITE = 15
};

// Terminal interface
class Terminal {
public:
    Terminal();
    ~Terminal();
    
    // Main terminal loop
    void run();
    void stop();
    
    // Input/Output
    void print(const std::string& text, TerminalColor color = TerminalColor::WHITE);
    void println(const std::string& text, TerminalColor color = TerminalColor::WHITE);
    void print_error(const std::string& error);
    void print_warning(const std::string& warning);
    void print_info(const std::string& info);
    
    std::string read_line();
    char read_char();
    
    // Command processing
    Command parse_command(const std::string& input);
    bool execute_command(const Command& cmd);
    
    // Built-in commands
    void register_command(const std::string& name, 
                         std::function<void(const std::vector<std::string>&)> handler,
                         const std::string& description = "");
    
    // Terminal control
    void clear_screen();
    void set_cursor_position(int x, int y);
    void show_cursor(bool show);
    
    // History
    void add_to_history(const std::string& command);
    std::vector<std::string> get_history() const;
    void clear_history();
    
    // Environment variables
    void set_environment_variable(const std::string& name, const std::string& value);
    std::string get_environment_variable(const std::string& name) const;
    
    // Prompt customization
    void set_prompt(const std::string& prompt);
    std::string get_prompt() const;
    
private:
    bool running_;
    std::string prompt_;
    std::string current_directory_;
    std::vector<std::string> command_history_;
    size_t history_index_;
    
    // Environment variables
    std::unordered_map<std::string, std::string> environment_;
    
    // Built-in command handlers
    std::unordered_map<std::string, std::function<void(const std::vector<std::string>&)>> builtin_commands_;
    std::unordered_map<std::string, std::string> command_descriptions_;
    
    // Built-in command implementations
    void cmd_help(const std::vector<std::string>& args);
    void cmd_exit(const std::vector<std::string>& args);
    void cmd_clear(const std::vector<std::string>& args);
    void cmd_echo(const std::vector<std::string>& args);
    void cmd_pwd(const std::vector<std::string>& args);
    void cmd_cd(const std::vector<std::string>& args);
    void cmd_ls(const std::vector<std::string>& args);
    void cmd_mkdir(const std::vector<std::string>& args);
    void cmd_rmdir(const std::vector<std::string>& args);
    void cmd_touch(const std::vector<std::string>& args);
    void cmd_rm(const std::vector<std::string>& args);
    void cmd_cat(const std::vector<std::string>& args);
    void cmd_ps(const std::vector<std::string>& args);
    void cmd_kill(const std::vector<std::string>& args);
    void cmd_mount(const std::vector<std::string>& args);
    void cmd_umount(const std::vector<std::string>& args);
    void cmd_df(const std::vector<std::string>& args);
    void cmd_env(const std::vector<std::string>& args);
    void cmd_export(const std::vector<std::string>& args);
    void cmd_history(const std::vector<std::string>& args);
    void cmd_uname(const std::vector<std::string>& args);
    void cmd_date(const std::vector<std::string>& args);
    void cmd_uptime(const std::vector<std::string>& args);
    void cmd_free(const std::vector<std::string>& args);
    void cmd_debug_cpu(const std::vector<std::string>& args);
    void cmd_debug_memory(const std::vector<std::string>& args);
    void cmd_debug_processes(const std::vector<std::string>& args);
    
    // Helper functions
    void initialize_builtin_commands();
    void print_prompt();
    std::string expand_variables(const std::string& input) const;
    std::vector<std::string> tokenize(const std::string& input) const;
    void handle_special_keys();
    
    // Color support
    std::string get_color_code(TerminalColor color) const;
    void set_text_color(TerminalColor color);
    void reset_text_formatting();
};

// Console utilities
class Console {
public:
    static void write(const std::string& text);
    static void writeln(const std::string& text);
    static std::string read_line();
    static char read_char();
    static void clear();
    static void set_cursor_position(int x, int y);
    static void get_cursor_position(int& x, int& y);
    static void show_cursor(bool show);
    static void set_text_color(TerminalColor foreground, TerminalColor background = TerminalColor::BLACK);
    static void reset_formatting();
    
private:
    static bool is_windows();
    static void setup_console();
};

} // namespace MockOS

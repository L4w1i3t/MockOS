#pragma once

#include <cstdint>
#include <vector>
#include <memory>
#include <unordered_map>

namespace MockOS {

// Page size constants
constexpr size_t PAGE_SIZE = 4096;
constexpr size_t PAGE_SHIFT = 12;
constexpr size_t PAGE_MASK = PAGE_SIZE - 1;

// Memory protection flags
enum class MemoryProtection : uint8_t {
    NONE = 0,
    READ = 1,
    WRITE = 2,
    EXECUTE = 4,
    RW = READ | WRITE,
    RX = READ | EXECUTE,
    RWX = READ | WRITE | EXECUTE
};

// Virtual memory address space
constexpr uint64_t KERNEL_SPACE_START = 0xFFFF800000000000ULL;
constexpr uint64_t USER_SPACE_END = 0x00007FFFFFFFFFFFULL;

// Memory region structure
struct MemoryRegion {
    uint64_t virtual_address;
    uint64_t physical_address;
    size_t size;
    MemoryProtection protection;
    bool is_mapped;
};

// Page table entry structure
struct PageTableEntry {
    uint64_t present : 1;
    uint64_t writable : 1;
    uint64_t user_accessible : 1;
    uint64_t write_through : 1;
    uint64_t cache_disabled : 1;
    uint64_t accessed : 1;
    uint64_t dirty : 1;
    uint64_t page_size : 1;
    uint64_t global : 1;
    uint64_t available : 3;
    uint64_t physical_address : 40;
    uint64_t reserved : 11;
    uint64_t execute_disable : 1;
};

class MemoryManager {
public:
    explicit MemoryManager(size_t total_memory_size);
    ~MemoryManager();
    
    // Physical memory management
    uint64_t allocate_physical_page();
    void free_physical_page(uint64_t physical_address);
    bool is_physical_address_valid(uint64_t address) const;
    
    // Virtual memory management
    bool map_page(uint64_t virtual_address, uint64_t physical_address, MemoryProtection protection);
    bool unmap_page(uint64_t virtual_address);
    uint64_t get_physical_address(uint64_t virtual_address) const;
    
    // Memory allocation
    void* allocate_virtual_memory(size_t size, MemoryProtection protection);
    bool free_virtual_memory(void* address, size_t size);
    
    // Memory access
    bool read_memory(uint64_t address, void* buffer, size_t size);
    bool write_memory(uint64_t address, const void* buffer, size_t size);
    
    // Template functions for typed access
    template<typename T>
    bool read(uint64_t address, T& value) {
        return read_memory(address, &value, sizeof(T));
    }
    
    template<typename T>
    bool write(uint64_t address, const T& value) {
        return write_memory(address, &value, sizeof(T));
    }
    
    // Memory region management
    bool create_memory_region(uint64_t virtual_address, size_t size, MemoryProtection protection);
    bool destroy_memory_region(uint64_t virtual_address);
    MemoryRegion* find_memory_region(uint64_t virtual_address);
    
    // Page table management
    void set_page_directory(uint64_t cr3_value);
    uint64_t get_page_directory() const { return page_directory_physical_; }
    
    // Statistics
    size_t get_total_memory() const { return total_memory_size_; }
    size_t get_used_memory() const { return used_memory_; }
    size_t get_free_memory() const { return total_memory_size_ - used_memory_; }
    
    // Debug support
    void dump_memory_map() const;
    void dump_page_tables() const;
    bool validate_memory_integrity() const;
    
private:
    // Physical memory
    std::vector<uint8_t> physical_memory_;
    std::vector<bool> physical_page_bitmap_;
    size_t total_memory_size_;
    size_t used_memory_;
    
    // Virtual memory structures
    uint64_t page_directory_physical_;
    std::unordered_map<uint64_t, MemoryRegion> memory_regions_;
    
    // Helper functions
    uint64_t virtual_to_page_number(uint64_t virtual_address) const;
    uint64_t page_number_to_virtual(uint64_t page_number) const;
    bool is_address_canonical(uint64_t address) const;
    
    // Page table operations
    PageTableEntry* get_page_table_entry(uint64_t virtual_address);
    void flush_tlb();
    
    // Bitmap operations
    size_t find_free_physical_page();
    void mark_physical_page_used(size_t page_index);
    void mark_physical_page_free(size_t page_index);
};

// Memory exception types
class MemoryException : public std::exception {
public:
    explicit MemoryException(const std::string& message) : message_(message) {}
    const char* what() const noexcept override { return message_.c_str(); }
private:
    std::string message_;
};

class PageFaultException : public MemoryException {
public:
    PageFaultException(uint64_t address, const std::string& reason)
        : MemoryException("Page fault at address 0x" + std::to_string(address) + ": " + reason)
        , fault_address_(address) {}
    
    uint64_t get_fault_address() const { return fault_address_; }
    
private:
    uint64_t fault_address_;
};

} // namespace MockOS

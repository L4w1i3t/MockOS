#include "memory/memory_manager.hpp"
#include <stdexcept>
#include <cstring>
#include <iostream>

namespace MockOS {

MemoryManager::MemoryManager(size_t total_memory_size)
    : total_memory_size_(total_memory_size)
    , used_memory_(0)
    , page_directory_physical_(0) {
    
    if (total_memory_size == 0) {
        throw std::invalid_argument("Memory size cannot be zero");
    }
    
    // Allocate physical memory
    physical_memory_.resize(total_memory_size);
    
    // Initialize page bitmap
    size_t page_count = total_memory_size / PAGE_SIZE;
    physical_page_bitmap_.resize(page_count, false);
    
    // Reserve first page (NULL page)
    if (page_count > 0) {
        physical_page_bitmap_[0] = true;
        used_memory_ += PAGE_SIZE;
    }
    
    std::cout << "MemoryManager initialized with " << total_memory_size / 1024 / 1024 
              << " MB of memory (" << page_count << " pages)" << std::endl;
}

MemoryManager::~MemoryManager() = default;

uint64_t MemoryManager::allocate_physical_page() {
    size_t page_index = find_free_physical_page();
    if (page_index == SIZE_MAX) {
        return 0; // Out of memory
    }
    
    mark_physical_page_used(page_index);
    used_memory_ += PAGE_SIZE;
    
    return page_index * PAGE_SIZE;
}

void MemoryManager::free_physical_page(uint64_t physical_address) {
    if (physical_address % PAGE_SIZE != 0) {
        throw std::invalid_argument("Physical address not page-aligned");
    }
    
    size_t page_index = physical_address / PAGE_SIZE;
    if (page_index >= physical_page_bitmap_.size()) {
        throw std::out_of_range("Physical address out of range");
    }
    
    if (!physical_page_bitmap_[page_index]) {
        throw std::logic_error("Attempting to free already free page");
    }
    
    mark_physical_page_free(page_index);
    used_memory_ -= PAGE_SIZE;
}

bool MemoryManager::read_memory(uint64_t address, void* buffer, size_t size) {
    if (address + size > total_memory_size_) {
        return false;
    }
    
    std::memcpy(buffer, &physical_memory_[address], size);
    return true;
}

bool MemoryManager::write_memory(uint64_t address, const void* buffer, size_t size) {
    if (address + size > total_memory_size_) {
        return false;
    }
    
    std::memcpy(&physical_memory_[address], buffer, size);
    return true;
}

bool MemoryManager::is_physical_address_valid(uint64_t address) const {
    return address < total_memory_size_;
}

size_t MemoryManager::find_free_physical_page() {
    for (size_t i = 1; i < physical_page_bitmap_.size(); ++i) { // Skip page 0
        if (!physical_page_bitmap_[i]) {
            return i;
        }
    }
    return SIZE_MAX; // No free page found
}

void MemoryManager::mark_physical_page_used(size_t page_index) {
    if (page_index < physical_page_bitmap_.size()) {
        physical_page_bitmap_[page_index] = true;
    }
}

void MemoryManager::mark_physical_page_free(size_t page_index) {
    if (page_index < physical_page_bitmap_.size()) {
        physical_page_bitmap_[page_index] = false;
    }
}

void MemoryManager::dump_memory_map() const {
    std::cout << "Memory Map:\n";
    std::cout << "  Total Memory: " << total_memory_size_ / 1024 / 1024 << " MB\n";
    std::cout << "  Used Memory:  " << used_memory_ / 1024 / 1024 << " MB\n";
    std::cout << "  Free Memory:  " << get_free_memory() / 1024 / 1024 << " MB\n";
    std::cout << "  Pages Total:  " << physical_page_bitmap_.size() << "\n";
    
    size_t used_pages = 0;
    for (bool used : physical_page_bitmap_) {
        if (used) used_pages++;
    }
    std::cout << "  Pages Used:   " << used_pages << "\n";
    std::cout << "  Pages Free:   " << (physical_page_bitmap_.size() - used_pages) << "\n";
}

} // namespace MockOS

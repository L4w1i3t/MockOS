#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <fstream>

namespace MockOS {

// File types
enum class FileType {
    REGULAR,
    DIRECTORY,
    SYMLINK,
    DEVICE,
    PIPE,
    SOCKET
};

// File permissions
enum class FilePermission : uint16_t {
    OWNER_READ = 0400,
    OWNER_WRITE = 0200,
    OWNER_EXECUTE = 0100,
    GROUP_READ = 0040,
    GROUP_WRITE = 0020,
    GROUP_EXECUTE = 0010,
    OTHER_READ = 0004,
    OTHER_WRITE = 0002,
    OTHER_EXECUTE = 0001,
    
    // Common combinations
    OWNER_RWX = OWNER_READ | OWNER_WRITE | OWNER_EXECUTE,
    GROUP_RX = GROUP_READ | GROUP_EXECUTE,
    OTHER_RX = OTHER_READ | OTHER_EXECUTE,
    DEFAULT_FILE = OWNER_READ | OWNER_WRITE | GROUP_READ | OTHER_READ,
    DEFAULT_DIR = OWNER_RWX | GROUP_RX | OTHER_RX
};

// File status structure
struct FileStat {
    uint64_t inode;
    FileType type;
    uint16_t permissions;
    uint32_t uid;
    uint32_t gid;
    uint64_t size;
    uint64_t created_time;
    uint64_t modified_time;
    uint64_t accessed_time;
    uint32_t link_count;
};

// Directory entry
struct DirectoryEntry {
    std::string name;
    uint64_t inode;
    FileType type;
};

// Abstract file system interface
class FileSystem {
public:
    virtual ~FileSystem() = default;
    
    // File operations
    virtual bool create_file(const std::string& path, FilePermission permissions) = 0;
    virtual bool delete_file(const std::string& path) = 0;
    virtual bool file_exists(const std::string& path) const = 0;
    virtual FileStat get_file_stat(const std::string& path) const = 0;
    
    // Directory operations
    virtual bool create_directory(const std::string& path, FilePermission permissions) = 0;
    virtual bool delete_directory(const std::string& path) = 0;
    virtual std::vector<DirectoryEntry> list_directory(const std::string& path) const = 0;
    
    // I/O operations
    virtual std::unique_ptr<class FileHandle> open_file(const std::string& path, int flags) = 0;
    
    // File system operations
    virtual uint64_t get_total_space() const = 0;
    virtual uint64_t get_free_space() const = 0;
    virtual std::string get_filesystem_type() const = 0;
};

// File handle for I/O operations
class FileHandle {
public:
    virtual ~FileHandle() = default;
    
    virtual ssize_t read(void* buffer, size_t count) = 0;
    virtual ssize_t write(const void* buffer, size_t count) = 0;
    virtual off_t seek(off_t offset, int whence) = 0;
    virtual off_t tell() const = 0;
    virtual bool flush() = 0;
    virtual void close() = 0;
    
    virtual FileStat get_stat() const = 0;
    virtual bool is_open() const = 0;
};

// Virtual File System (VFS)
class VFS {
public:
    VFS();
    ~VFS();
    
    // Mount operations
    bool mount(std::shared_ptr<FileSystem> filesystem, const std::string& mount_point);
    bool unmount(const std::string& mount_point);
    
    // File operations
    bool create_file(const std::string& path, FilePermission permissions = FilePermission::DEFAULT_FILE);
    bool delete_file(const std::string& path);
    bool file_exists(const std::string& path) const;
    FileStat get_file_stat(const std::string& path) const;
    
    // Directory operations
    bool create_directory(const std::string& path, FilePermission permissions = FilePermission::DEFAULT_DIR);
    bool delete_directory(const std::string& path);
    std::vector<DirectoryEntry> list_directory(const std::string& path) const;
    
    // I/O operations
    std::unique_ptr<FileHandle> open_file(const std::string& path, int flags);
    
    // Path operations
    std::string resolve_path(const std::string& path) const;
    std::string get_parent_directory(const std::string& path) const;
    std::string get_filename(const std::string& path) const;
    
    // Working directory
    std::string get_current_directory() const { return current_directory_; }
    bool change_directory(const std::string& path);
    
    // File system information
    std::vector<std::string> get_mount_points() const;
    std::shared_ptr<FileSystem> get_filesystem(const std::string& path) const;
    
private:
    std::unordered_map<std::string, std::shared_ptr<FileSystem>> mounted_filesystems_;
    std::string current_directory_;
    
    // Helper functions
    std::pair<std::shared_ptr<FileSystem>, std::string> resolve_filesystem(const std::string& path) const;
    std::string normalize_path(const std::string& path) const;
    bool is_absolute_path(const std::string& path) const;
};

// In-memory file system implementation
class MemoryFileSystem : public FileSystem {
public:
    MemoryFileSystem();
    ~MemoryFileSystem() override;
    
    // FileSystem interface implementation
    bool create_file(const std::string& path, FilePermission permissions) override;
    bool delete_file(const std::string& path) override;
    bool file_exists(const std::string& path) const override;
    FileStat get_file_stat(const std::string& path) const override;
    
    bool create_directory(const std::string& path, FilePermission permissions) override;
    bool delete_directory(const std::string& path) override;
    std::vector<DirectoryEntry> list_directory(const std::string& path) const override;
    
    std::unique_ptr<FileHandle> open_file(const std::string& path, int flags) override;
    
    uint64_t get_total_space() const override { return total_space_; }
    uint64_t get_free_space() const override { return total_space_ - used_space_; }
    std::string get_filesystem_type() const override { return "memfs"; }
    
private:
    struct InodeData {
        FileStat stat;
        std::vector<uint8_t> data;  // For regular files
        std::vector<DirectoryEntry> entries;  // For directories
    };
    
    std::unordered_map<uint64_t, InodeData> inodes_;
    std::unordered_map<std::string, uint64_t> path_to_inode_;
    uint64_t next_inode_;
    uint64_t total_space_;
    uint64_t used_space_;
    
    uint64_t allocate_inode();
    bool path_exists(const std::string& path) const;
    uint64_t get_current_time() const;
};

// Memory file handle
class MemoryFileHandle : public FileHandle {
public:
    MemoryFileHandle(std::vector<uint8_t>* data, const FileStat& stat, int flags);
    ~MemoryFileHandle() override;
    
    ssize_t read(void* buffer, size_t count) override;
    ssize_t write(const void* buffer, size_t count) override;
    off_t seek(off_t offset, int whence) override;
    off_t tell() const override { return position_; }
    bool flush() override { return true; }  // No-op for memory files
    void close() override { open_ = false; }
    
    FileStat get_stat() const override { return stat_; }
    bool is_open() const override { return open_; }
    
private:
    std::vector<uint8_t>* data_;
    FileStat stat_;
    int flags_;
    size_t position_;
    bool open_;
};

} // namespace MockOS

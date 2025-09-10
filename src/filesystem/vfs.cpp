#include "filesystem/vfs.hpp"
#include <sstream>
#include <algorithm>
#include <iostream>
#include <ctime>

namespace MockOS {

VFS::VFS() : current_directory_("/") {
    // Mount root memory filesystem
    auto root_fs = std::make_shared<MemoryFileSystem>();
    mount(root_fs, "/");
    
    // Create basic directory structure
    create_directory("/bin");
    create_directory("/dev");
    create_directory("/etc");
    create_directory("/home");
    create_directory("/tmp");
    create_directory("/usr");
    create_directory("/var");
    
    std::cout << "VFS initialized with root memory filesystem" << std::endl;
}

VFS::~VFS() = default;

bool VFS::mount(std::shared_ptr<FileSystem> filesystem, const std::string& mount_point) {
    std::string normalized_path = normalize_path(mount_point);
    mounted_filesystems_[normalized_path] = filesystem;
    return true;
}

std::string VFS::normalize_path(const std::string& path) const {
    if (path.empty() || path[0] != '/') {
        return current_directory_ + "/" + path;
    }
    return path;
}

bool VFS::create_directory(const std::string& path, FilePermission permissions) {
    auto [filesystem, fs_path] = resolve_filesystem(path);
    if (!filesystem) {
        return false;
    }
    
    return filesystem->create_directory(fs_path, permissions);
}

std::vector<DirectoryEntry> VFS::list_directory(const std::string& path) const {
    auto [filesystem, fs_path] = resolve_filesystem(path);
    if (!filesystem) {
        return {};
    }
    
    return filesystem->list_directory(fs_path);
}

std::pair<std::shared_ptr<FileSystem>, std::string> 
VFS::resolve_filesystem(const std::string& path) const {
    std::string normalized = normalize_path(path);
    
    // Find the longest matching mount point
    std::string best_mount;
    std::shared_ptr<FileSystem> best_fs;
    
    for (const auto& [mount_point, filesystem] : mounted_filesystems_) {
        if (normalized.starts_with(mount_point) && mount_point.length() > best_mount.length()) {
            best_mount = mount_point;
            best_fs = filesystem;
        }
    }
    
    if (best_fs) {
        std::string relative_path = normalized.substr(best_mount.length());
        if (relative_path.empty() || relative_path[0] != '/') {
            relative_path = "/" + relative_path;
        }
        return {best_fs, relative_path};
    }
    
    return {nullptr, ""};
}

MemoryFileSystem::MemoryFileSystem()
    : next_inode_(1)
    , total_space_(100 * 1024 * 1024) // 100 MB
    , used_space_(0) {
    
    // Create root directory
    InodeData root_data;
    root_data.stat.inode = next_inode_++;
    root_data.stat.type = FileType::DIRECTORY;
    root_data.stat.permissions = static_cast<uint16_t>(FilePermission::DEFAULT_DIR);
    root_data.stat.size = 0;
    root_data.stat.created_time = get_current_time();
    root_data.stat.modified_time = root_data.stat.created_time;
    root_data.stat.accessed_time = root_data.stat.created_time;
    
    inodes_[root_data.stat.inode] = std::move(root_data);
    path_to_inode_["/"] = root_data.stat.inode;
}

MemoryFileSystem::~MemoryFileSystem() = default;

bool MemoryFileSystem::create_directory(const std::string& path, FilePermission permissions) {
    if (path_exists(path)) {
        return false; // Already exists
    }
    
    uint64_t inode = allocate_inode();
    if (inode == 0) {
        return false;
    }
    
    InodeData dir_data;
    dir_data.stat.inode = inode;
    dir_data.stat.type = FileType::DIRECTORY;
    dir_data.stat.permissions = static_cast<uint16_t>(permissions);
    dir_data.stat.size = 0;
    dir_data.stat.created_time = get_current_time();
    dir_data.stat.modified_time = dir_data.stat.created_time;
    dir_data.stat.accessed_time = dir_data.stat.created_time;
    
    inodes_[inode] = std::move(dir_data);
    path_to_inode_[path] = inode;
    
    return true;
}

std::vector<DirectoryEntry> MemoryFileSystem::list_directory(const std::string& path) const {
    auto it = path_to_inode_.find(path);
    if (it == path_to_inode_.end()) {
        return {}; // Directory doesn't exist
    }
    
    auto inode_it = inodes_.find(it->second);
    if (inode_it == inodes_.end() || inode_it->second.stat.type != FileType::DIRECTORY) {
        return {}; // Not a directory
    }
    
    return inode_it->second.entries;
}

bool MemoryFileSystem::path_exists(const std::string& path) const {
    return path_to_inode_.find(path) != path_to_inode_.end();
}

uint64_t MemoryFileSystem::allocate_inode() {
    return next_inode_++;
}

uint64_t MemoryFileSystem::get_current_time() const {
    return static_cast<uint64_t>(std::time(nullptr));
}

bool MemoryFileSystem::create_file(const std::string& path, FilePermission permissions) {
    (void)path;        // Suppress unused parameter warning
    (void)permissions; // Suppress unused parameter warning
    // Basic implementation - to be expanded
    return false;
}

bool MemoryFileSystem::delete_file(const std::string& path) {
    (void)path; // Suppress unused parameter warning
    // Basic implementation - to be expanded
    return false;
}

bool MemoryFileSystem::file_exists(const std::string& path) const {
    return path_exists(path);
}

FileStat MemoryFileSystem::get_file_stat(const std::string& path) const {
    auto it = path_to_inode_.find(path);
    if (it != path_to_inode_.end()) {
        auto inode_it = inodes_.find(it->second);
        if (inode_it != inodes_.end()) {
            return inode_it->second.stat;
        }
    }
    return {}; // Return empty stat on error
}

bool MemoryFileSystem::delete_directory(const std::string& path) {
    (void)path; // Suppress unused parameter warning
    // Basic implementation - to be expanded
    return false;
}

std::unique_ptr<FileHandle> MemoryFileSystem::open_file(const std::string& path, int flags) {
    (void)path;  // Suppress unused parameter warning
    (void)flags; // Suppress unused parameter warning
    // Basic implementation - to be expanded
    return nullptr;
}

} // namespace MockOS

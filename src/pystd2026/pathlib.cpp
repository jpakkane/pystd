// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#include <pystd2026/pathlib.hpp>
#include <sys/stat.h>
#include <dirent.h>
#include <assert.h>
#include <errno.h>
#include <unistd.h>

// Currently does only Posix paths.

namespace {

bool is_path_of_type(const char *path, unsigned int desired_type) {
    struct stat sb;
    if(stat(path, &sb) == 0) {
        return (sb.st_mode & S_IFMT) == desired_type;
    }
    return false;
}

} // namespace

namespace pystd2026 {

namespace {

bool glob_matches(const char *text,
                  const size_t text_offset,
                  const char *pattern,
                  const size_t pattern_offset) {
    const char text_char = text[text_offset];
    const char pattern_char = pattern[pattern_offset];
    if(text_char == '\0') {
        if(pattern_char == '\0') {
            return true;
        }
        return false;
    }
    if(pattern_char == '\0') {
        return false;
    }
    if(pattern_char == '?') {
        return glob_matches(text, text_offset + 1, pattern, pattern_offset + 1);
    } else if(pattern_char == '*') {
        if(text_offset == 0 && text_char == '.') {
            // Files with leading dots do not match star globs.
            return false;
        }
        if(pattern[pattern_offset + 1] == '\0') {
            // Pattern ends with a *, so it will match everything.
            return true;
        }
        size_t gap = 0;
        while(text[gap] != '\0') {
            if(glob_matches(text, text_offset + gap, pattern, pattern_offset + 1)) {
                return true;
            }
            ++gap;
        }
        return false;
    } else if(pattern_char == text_char) {
        return glob_matches(text, text_offset + 1, pattern, pattern_offset + 1);
    } else {
        return false;
    }
}

bool glob_matches(const char *text, const char *pattern) {
    return glob_matches(text, 0, pattern, 0);
}

void append_subdirs_of(const Path &root_, Vector<Path> &dirs) {
    Path root(root_); // Make a copy, because root_ may be in the vector and it may grow.
    DIR *d = root.is_empty() ? opendir(".") : opendir(root.c_str());
    if(!d) {
        return;
    }
    dirent *entry = readdir(d);
    unique_ptr<DIR, DirCloser> dc(d);
    while(entry) {
        // Entries with a leading dot do not match globs.
        if(entry->d_type == DT_DIR && entry->d_name[0] != '.') {
            dirs.push_back(root / entry->d_name);
        }
        entry = readdir(d);
    }
}

Vector<Path> glob_starstar_dirs(const Path &root) {
    Vector<Path> all_subdirs;
    append_subdirs_of(root, all_subdirs);
    size_t i = 0;
    while(i < all_subdirs.size()) {
        append_subdirs_of(all_subdirs[i], all_subdirs);
        ++i;
    }
    return all_subdirs;
}

} // namespace

FileDescriptor::FileDescriptor(FileDescriptor &&o) noexcept {
    fd = o.fd;
    o.fd = 0;
}

FileDescriptor &FileDescriptor::operator=(FileDescriptor &&o) noexcept {
    if(this == &o) {
        return *this;
    }
    if(fd != 0) {
        close(fd);
    }
    fd = o.fd;
    o.fd = 0;
    return *this;
}

FileDescriptor::~FileDescriptor() {
    if(fd >= 0) {
        close(fd);
    }
}

int FileDescriptor::get() const noexcept { return fd; }

void ::pystd2026::FileDescriptor::clear() noexcept {
    if(fd >= 0) {
        close(fd);
        fd = -1;
    }
}

int ::pystd2026::FileDescriptor::release() noexcept {
    int rval = fd;
    fd = -1;
    return rval;
}

::pystd2026::FileDescriptor &FileDescriptor::operator=(int new_fd) noexcept {
    if(fd == new_fd) {
        return *this;
    }
    if(fd >= 0) {
        close(fd);
    }
    fd = new_fd;
    return *this;
}

Path::Path(const char *path) : buf{path} {
    while(!buf.is_empty() && buf.back() == '/') {
        buf.pop_back();
    }
}

Path::Path(CString path) : buf{move(path)} {
    while(!buf.is_empty() && buf.back() == '/') {
        buf.pop_back();
    }
}

bool Path::exists() const noexcept {
    struct stat sb;
    return stat(buf.c_str(), &sb) == 0;
}

bool Path::is_file() const noexcept { return is_path_of_type(buf.c_str(), S_IFREG); }

bool Path::is_dir() const noexcept { return is_path_of_type(buf.c_str(), S_IFDIR); }

bool Path::is_symlink() const noexcept { return is_path_of_type(buf.c_str(), S_IFLNK); }

bool Path::is_socket() const noexcept { return is_path_of_type(buf.c_str(), S_IFSOCK); }

bool Path::is_fifo() const noexcept { return is_path_of_type(buf.c_str(), S_IFIFO); }

bool Path::is_abs() const { return (!buf.is_empty() && buf[0] == '/'); }

Path Path::operator/(const Path &o) const noexcept {
    if(o.is_abs() || buf.is_empty()) {
        return o;
    }
    assert(buf.back() != '/');
    CString newpath = buf;
    newpath.append('/');
    newpath += o.buf;
    return Path(move(newpath));
}

Path Path::operator/(const char *str) const noexcept {
    Path p(str);
    return *this / p;
}

Path Path::operator/(const CString &str) const noexcept { return *this / str.c_str(); }

CString Path::extension() const {
    auto loc = buf.rfind('.');
    if(loc == (size_t)-1) {
        return CString();
    }
    return buf.substr(loc);
}

Path Path::filename() const {
    auto loc = buf.rfind('/');
    if(loc == (size_t)-1) {
        return Path(buf);
    }
    return Path(buf.substr(loc + 1));
}

Vector<CString> Path::split() const { return buf.split_by('/'); }

Optional<Bytes> Path::load_bytes() {
    FILE *f = fopen(buf.c_str(), "rb");
    if(!f) {
        return Optional<Bytes>();
    }
    fseek(f, 0, SEEK_END);
    const auto file_size = ftell(f);
    fseek(f, 0, SEEK_SET);
    Bytes contents;
    contents.resize_to(file_size);
    auto bytes_read = fread(contents.data(), 1, file_size, f);
    if(ferror(f) != 0) {
        fclose(f);
        return Optional<Bytes>();
    }
    fclose(f);
    if(bytes_read != (size_t)file_size) {
        return Optional<Bytes>();
    }
    return Optional<Bytes>(move(contents));
}

Optional<U8String> Path::load_text() {
    auto raw = load_bytes();
    if(!raw) {
        return Optional<U8String>();
    }
    try {
        U8String u(move(*raw));
        return Optional<U8String>(move(u));
    } catch(...) {
    }
    return Optional<U8String>();
}

bool Path::try_write_bytes(const char *data, size_t data_size) noexcept {
    FILE *f = fopen(buf.c_str(), "wb");
    if(!f) {
        return false;
    }
    auto rc = fwrite(data, 1, data_size, f);
    if(rc != data_size) {
        return false;
    }
    rc = fclose(f);
    if(rc != 0) {
        return false;
    }

    return true;
}

void Path::write_bytes(const char *data, size_t data_size) {
    if(!try_write_bytes(data, data_size)) {
        throw_errno_error();
    }
}

void Path::mkdir() {
    if(::mkdir(c_str(), S_IRWXU) != 0) {
        throw_errno_error();
    }
}

void Path::replace_extension(CStringView new_extension) {
    // FIXME, assumes an extension can be found before
    // a path separator.
    auto extpoint = buf.rfind('.');
    if(extpoint == (size_t)-1) {
        buf += new_extension;
    } else {
        while(buf.size() > extpoint) {
            buf.pop_back();
        }
        buf += new_extension;
    }
}

bool Path::rename_to(const Path &targetname) const noexcept {
    if(targetname.is_dir()) {
        fprintf(stderr, "Can not rename a file to a directory.");
        return false;
    }
    auto rc = rename(c_str(), targetname.c_str());
    if(rc != 0) {
        perror(nullptr);
    }
    return rc == 0;
}

GlobResult Path::glob(const char *pattern) { return GlobResult(*this, pattern); }

class GlobResultInternal {
public:
    GlobResultInternal(const Path &path, const char *glob_pattern)
        : root_dir{path}, pattern{glob_pattern}, parts(pattern.split_by('/')) {
        bool starstar_used = false;
        for(const auto &part : parts) {
            if(part == "**") {
                if(starstar_used) {
                    throw PyException("Multiple ** operators in a glob lookup not yet supported.");
                }
                starstar_used = true;
            } else {
                if(part.find("**") != (size_t)-1) {
                    throw PyException("The ** operator must be its own full segment.");
                }
            }
        }
        enter_subdir(Path(), root_dir.c_str());
    }

    Optional<Path> next() {
        while(true) {
            if(dir_stack.is_empty()) {
                return {};
            }
            const bool is_last_part = dir_stack.back().part_number == parts.size() - 1;
            dirent *entry = readdir(dir_stack.back().d.get());
            if(!entry) {
                dir_stack.pop_back();
                continue;
            }
            if(entry->d_name[0] == '.') {
                if(entry->d_name[1] == '\0') {
                    continue;
                }
                if(entry->d_name[1] == '.' && entry->d_name[2] == '\0') {
                    continue;
                }
            }
            if(glob_matches(entry->d_name, parts[dir_stack.back().part_number].c_str())) {
                if(is_last_part) {
                    return dir_stack.back().path / entry->d_name;
                } else {
                    if(entry->d_type == DT_DIR) {
                        enter_subdir(dir_stack.back().path, entry->d_name);
                    }
                }
            }
        }
    }

private:
    void enter_subdir(const Path &parent_dir, const char *subdir_name) {
        Path full_path = parent_dir / subdir_name;
        auto *sd = full_path.is_empty() ? opendir(".") : opendir(full_path.c_str());
        const auto new_depth = dir_stack.is_empty() ? 0 : dir_stack.back().part_number + 1;
        if(sd) {
            dir_stack.emplace_back(new_depth, move(subdir_name), unique_ptr<DIR, DirCloser>(sd));
            const bool do_starstar = parts[new_depth] == "**";
            if(do_starstar) {
                // ** may expand to empty.
                DIR *pd = parent_dir.is_empty() ? opendir(".") : opendir(parent_dir.c_str());
                if(pd) {
                    dir_stack.emplace_back(
                        new_depth + 1, parent_dir, unique_ptr<DIR, DirCloser>(pd));
                }
                auto sstar_dirs = glob_starstar_dirs(subdir_name);
                for(auto &sdir : sstar_dirs) {
                    auto *ssd = opendir(sdir.c_str());
                    if(ssd) {
                        dir_stack.emplace_back(
                            new_depth + 1, move(sdir), unique_ptr<DIR, DirCloser>(ssd));
                    }
                }
            } else {
            }
        } else {
            // Dir can not be accessed, so ignore it. Happens e.g. when
            // you don't have access rights or the directory was deleted
            // before we could access it.
        }
    }

    struct DirSearchState {
        size_t part_number;
        Path path;
        unique_ptr<DIR, DirCloser> d;
    };
    Path root_dir;
    CString pattern;
    Vector<CString> parts;
    Vector<DirSearchState> dir_stack;
};

GlobResult::GlobResult(GlobResult &&o) noexcept = default;

GlobResult::~GlobResult() = default;

GlobResult::GlobResult(const Path &path, const char *glob_pattern)
    : p(new GlobResultInternal{path, glob_pattern}) {}

Optional<Path> GlobResult::next() {
    if(!p) {
        return Optional<Path>();
    }
    return p->next();
}

} // namespace pystd2026

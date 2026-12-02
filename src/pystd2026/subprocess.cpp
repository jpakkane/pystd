// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#include <pystd2026/subprocess.hpp>

#include <unistd.h>
#include <sys/wait.h>

namespace pystd2026 {

::pystd2026::Expected<CompletedProcess, int> run_subprocess(::pystd2026::ProcessParameters params) {
    if(params.shell) {
        fprintf(stderr, "Shell not implemented yet.");
        return ::pystd2026::Unexpected<int>(-1);
    }

    if(params.args.is_empty()) {
        fprintf(stderr, "Command to run missing.");
        return ::pystd2026::Unexpected<int>(-1);
    }

    const char *path = params.args[0].c_str();
    ::pystd2026::Vector<const char *> argv;
    argv.reserve(params.args.size());
    for(const auto &a : params.args) {
        argv.push_back(a.c_str());
    }
    argv.push_back(nullptr);
    char *const *argvp = (char *const *)(argv.data());

    pid_t pid = fork();
    if(pid < 0) {
        perror("fork");
        return ::pystd2026::Unexpected<int>(-1);
    }
    if(pid == 0) {
        int rc = execvp(path, argvp);
        perror("Exec");
        _exit(rc);
    }

    CompletedProcess value;
    if(waitpid(pid, &value.returncode, 0) < 0) {
        perror("exec");
        return ::pystd2026::Unexpected<int>(-1);
    }

    return value;
}

} // namespace pystd2026
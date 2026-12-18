// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#include <pystd2026/subprocess.hpp>

#include <unistd.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <fcntl.h>

namespace pystd2026 {

::pystd2026::Expected<CompletedProcess, int>
run_subprocess(::pystd2026::ProcessParameters params) noexcept {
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
        perror("waitpid");
        return ::pystd2026::Unexpected<int>(-1);
    }

    return value;
}

Popen::Popen() noexcept { abort(); }

Popen::~Popen() { wait_for_child(); }

::pystd2026::Optional<int> Popen::poll() {
    if(child_waited_for) {
        return child_rc;
    }
    auto res = waitpid(child_pid, &child_rc, WNOHANG);
    if(res == 0) {
        return {};
    } else if(res > 0) {
        child_waited_for = true;
        return child_rc;
    } else {
        perror("Child polling failed.");
        return {};
    }
}

int Popen::wait() {
    wait_for_child();
    return child_rc;
}

CompletedProcess Popen::communicate(::pystd2026::Span<const char> input) {
    size_t bytes_written = 0;
    CompletedProcess out;
    const size_t block_size = 4096;
    char buf[block_size];
    const timespec delay_time{.tv_sec = 0, .tv_nsec = 100'000'000};
    while(true) {
        const auto child_status = ::kill(child_pid, 0);
        if(child_status < 0) {
            wait_for_child();
        } else {
            if(capture_stdin && bytes_written < input.size_bytes()) {
                auto num_written = write(stdin_fd.get(), input.data() + bytes_written, block_size);
                if(num_written < 0) {
                    perror("Writing to child process failed.\n");
                    abort();
                }
                bytes_written += num_written;
            }
        }

        // FIXME, read for as long as there is data in the pipe.
        if(capture_stdout) {
            auto read_bytes = ::read(stdout_fd.get(), buf, block_size);
            if(read_bytes < 0) {
                perror("Reading stdout of child process failed.\n");
                abort();
            }
            struct ProcessOutput {
                ::pystd2026::Bytes stdout, stderr;
            };

            out.stdout.append(buf, buf + read_bytes);
        }
        if(capture_stderr) {
            auto read_bytes = ::read(stderr_fd.get(), buf, block_size);
            if(read_bytes < 0) {
                perror("Reading stderr of child process failed.\n");
                abort();
            }
            out.stderr.append(buf, buf + read_bytes);
        }

        if(child_waited_for) {
            out.returncode = child_rc;
            return out;
        }

        nanosleep(&delay_time, nullptr);
    }
};

void Popen::send_signal(int signal_id) {
    auto res = ::kill(child_pid, signal_id);
    if(res < 0) {
        fprintf(::stderr, "Sending signal failed: %s\n", strerror(errno));
    }
}

void Popen::terminate() { send_signal(SIGTERM); }

void Popen::kill() { send_signal(SIGKILL); }

int Popen::returncode() {
    wait_for_child();
    return child_rc;
}

void Popen::wait_for_child() {
    if(!child_waited_for) {
        if(waitpid(child_pid, &child_rc, 0) < 0) {
            perror("Waitpid failed.");
        }
        child_waited_for = true;
    }
}

bool Popen::launch_helper(Popen &obj, const ::pystd2026::ProcessParameters &params) {
    int stdin_pipe[2];
    int stdout_pipe[2];
    int stderr_pipe[2];

    const char *path = params.args[0].c_str();
    ::pystd2026::Vector<const char *> argv;
    argv.reserve(params.args.size());
    for(const auto &a : params.args) {
        argv.push_back(a.c_str());
    }
    argv.push_back(nullptr);
    char *const *argvp = (char *const *)(argv.data());

    if(params.capture_stdin) {
        if(pipe2(stdin_pipe, O_NONBLOCK) != 0) {
            return false;
        }
    }
    if(params.capture_stdout) {
        if(pipe2(stdout_pipe, O_NONBLOCK) != 0) {
            if(params.capture_stdin) {
                close(stdin_pipe[0]);
                close(stdin_pipe[1]);
            }
            return false;
        }
    }
    if(params.capture_stderr) {
        if(pipe2(stderr_pipe, O_NONBLOCK) != 0) {
            if(params.capture_stdin) {
                close(stdin_pipe[0]);
                close(stdin_pipe[1]);
            }
            if(params.capture_stdout) {
                close(stdout_pipe[0]);
                close(stdout_pipe[1]);
            }
            return false;
        }
    }

    pid_t pid = fork();
    if(pid < 0) {
        perror("fork");
    }
    if(pid == 0) {
        // In the child
        int rc;
        if(params.capture_stdout) {
            close(stdout_pipe[0]);
            rc = dup2(stdout_pipe[1], STDIN_FILENO);
            if(rc != 0) {
                perror("Dup2 failed.");
                _exit(rc);
            }
        }
        if(params.capture_stderr) {
            close(stderr_pipe[0]);
            rc = dup2(stderr_pipe[1], STDERR_FILENO);
            if(rc != 0) {
                perror("Dup2 failed.");
                _exit(rc);
            }
        }
        if(params.capture_stdin) {
            close(stdin_pipe[1]);
            rc = dup2(stdin_pipe[0], STDOUT_FILENO);
            if(rc != 0) {
                perror("Dup2 failed.");
                _exit(rc);
            }
        }

        rc = execvp(path, argvp);
        perror("Exec");
        _exit(rc);
    } else {
        obj.child_pid = pid;
        // in the parent.
        if(params.capture_stdout) {
            close(stdout_pipe[1]);
            obj.stdout_fd = stdout_pipe[0];
        }
        if(params.capture_stderr) {
            close(stderr_pipe[1]);
            obj.stderr_fd = stderr_pipe[0];
        }
        if(params.capture_stdin) {
            close(stdin_pipe[0]);
            obj.stdin_fd = stdin_pipe[1];
        }
    }

    return true;
}

::pystd2026::Optional<Popen> launch_popen(const ProcessParameters &params) noexcept {
    Popen obj;
    if(::pystd2026::Popen::launch_helper(obj, params)) {
        return obj;
    }
    return {};
}

} // namespace pystd2026

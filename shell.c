// this typedef just gives new names for clarity and shorter code
typedef unsigned long usize;      // size type for buffers and counts
typedef int proc_id;              // process id type
typedef int id_type;              // usually PID or PGID
typedef unsigned int uid;         // user id

// this struct holds lots of information about a process
// extracted from unistd.h
typedef struct {
    int sig_num;          // signal number
    int err_num;          // error number
    int code;             // signal code
    int trap_num;
    proc_id pid;
    unsigned int uid;
    int status;
    long user_time;
    long sys_time;
    long value;
    int int_val;
    void *ptr_val;
    int overrun;
    int timer_id;
    void *addr;
    long band;
    int fd;
    short addr_lsb;
    void *lower;
    void *upper;
    int pkey;
    void *call_addr;
    int syscall_num;
    unsigned int arch;
} proc_info;

// macros for waitid options
#define WAIT_ALL 0        // wait for any child
#define WAIT_EXITED 4     // wait for processes that exited

// system call wrappers, similar to what you find in unistd.h
int sys_write(int fd, const void *buf, usize count);
int sys_read(int fd, void *buf, usize count);
proc_id sys_fork(void);
int sys_waitid(id_type type, uid id, proc_info *info, int options, void*);
int sys_execve(const char *path, char *const argv[], char *const envp[]);

// minimal shell main function
int main() {
    char command[255];   // input buffer for command
    for (;;) {           // infinite loop for shell prompt
        sys_write(1, "#", 2);                          // print prompt to stdout (fd 1)
        int count = sys_read(0, command, 255);         // read command from stdin (fd 0)
        command[count - 1] = 0;                        // replace newline with null terminator
        proc_id fork_result = sys_fork();              // fork the process

        if (fork_result == 0) {                        // in child process
            sys_execve(command, 0, 0);                 // try to execute command
            break;                                     // if execve fails, exit child loop
        } else {                                       // in parent process
            proc_info info;                           
            sys_waitid(WAIT_ALL, 0, &info, WAIT_EXITED, 0); // wait for child to exit
        }
    }
}

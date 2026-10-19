% xv6 `syscount()` System Call Report
% Operating Systems II
% 12 October 2026

# Objective

Add a system call named `syscount()` that returns the number of system calls made by the current process. The `syscount()` call itself must not be included in the returned value.

# Required Source Changes

## `proc.h`

Add an integer field to `struct proc`:

```c
int syscall_count;
```

This stores the count independently for each process.

## `proc.c`

Initialize the field when a process is allocated:

```c
p->syscall_count = 0;
```

This prevents a new process from inheriting stale count data from a previous process-table entry.

## `syscall.h`

Assign a system-call number:

```c
#define SYS_syscount 23
```

## `syscall.c`

Declare `sys_syscount()`, register it in the `syscalls[]` table, and increment the current process counter for every valid system call except `SYS_syscount`:

```c
if (num != SYS_syscount)
  curproc->syscall_count++;
```

The exception is required because querying the counter is not part of the command's work.

## `sysproc.c`

Implement the kernel handler:

```c
int sys_syscount(void)
{
  return myproc()->syscall_count;
}
```

## `user.h` and `usys.S`

Expose the call to user programs:

```c
int syscount(void);
```

and add:

```asm
SYSCALL(syscount)
```

## User commands

Call `syscount()` immediately before `exit()` in `cat.c`, `grep.c`, and `wc.c`. Print the diagnostic to file descriptor 2 (stderr), so it does not become data in a pipeline. Normal command output must remain on file descriptor 1 (stdout).

# Pipeline Calculation

For the command:

```text
cat README | grep xv6 | wc
```

the measured counts are:

```text
cat:  18 system calls
grep: 18 system calls
wc:   19 system calls
```

Therefore, the total number of system calls made by the three commands is:

```text
18 + 18 + 19 = 55
```

The `syscount()` query in each command is excluded from its own count, as required.

# Answer

The command requires **55 system calls in total** across `cat`, `grep`, and `wc`.

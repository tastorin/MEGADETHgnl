*This project has been created as part of the 42 curriculum by tastorin.*

# get_next_line

## Description
The **get_next_line** project is a fundamental exercise in the 42 curriculum that focuses on file descriptor handling and static variables in C.  
The goal of the project is to implement a function capable of reading a file line by line, returning one line at a time each time the function is called.

This project helps develop a strong understanding of:
- Low-level file I/O
- Memory management
- Buffer handling
- Static variables and persistent state between function calls

## Instructions

### Compilation
The project must be compiled with the required flags:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

`BUFFER_SIZE` can be changed at compile time to test different buffer behaviors.

### Files
- `get_next_line.c` – main logic of the function
- `get_next_line_utils.c` – helper utility functions
- `get_next_line.h` – function prototypes and definitions

The function prototype is:
```c
char *get_next_line(int fd);
```

## Algorithm Explanation

The algorithm is based on reading from a file descriptor using a fixed-size buffer and storing unread data between calls.

1. A static variable (often called *stash*) stores leftover data between calls.
2. Data is read from the file descriptor into a buffer of size `BUFFER_SIZE`.
3. The buffer is appended to the stash until a newline character (`\n`) is found or EOF is reached.
4. Once a newline is found:
   - A line is extracted and returned.
   - The remaining data is kept in the stash for the next call.
5. Memory is carefully allocated and freed to avoid leaks and invalid reads.

This approach ensures:
- No data loss between calls
- Correct behavior regardless of buffer size
- Compliance with the project constraints

## Resources

- `man 2 read`
- `man 3 malloc`
- `man 3 free`
- The C Programming Language – Kernighan & Ritchie
- GNU C Library Documentation

### Use of AI
AI was not used for this project which was developed entirely manually.

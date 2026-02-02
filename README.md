*This project has been created as part of the 42 curriculum by borabi.*

# Get Next Line

## Description

Get Next Line is a project that implements a function to read a line from a file descriptor. The function reads one line at a time from a file or standard input, returning each line including the terminating newline character `\n` (except for the last line if it doesn't end with one).

The main goal of this project is to learn about:
- Static variables in C
- File descriptors and the `read()` system call
- Dynamic memory allocation
- Buffer management

## Instructions

### Compilation

Compile the project with the following command:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl
```

You can change the `BUFFER_SIZE` value to any positive integer:
- `BUFFER_SIZE=1` - reads one byte at a time
- `BUFFER_SIZE=42` - default value
- `BUFFER_SIZE=10000000` - reads large chunks at once

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Return Values

- Returns the line read (including `\n` if present)
- Returns `NULL` when there is nothing else to read or if an error occurred

## Algorithm Explanation

### How It Works

1. **Static Variable**: A static variable `str` is used to store leftover data between function calls. This allows the function to remember what was previously read but not yet returned.

2. **Reading Loop**: The function reads from the file descriptor into a temporary buffer of size `BUFFER_SIZE`. Each read is appended to the static string until a newline `\n` is found or EOF is reached.

3. **Line Extraction**: Once a newline is found (or EOF), the function extracts everything up to and including the newline as the current line to return.

4. **Remainder Storage**: Everything after the newline is kept in the static variable for the next call.

### Why This Algorithm?

- **Memory Efficient**: Only stores what's necessary between calls
- **Works with Any Buffer Size**: Whether `BUFFER_SIZE` is 1 or 10000000, the function works correctly
- **No Re-reading**: Data is read only once from the file descriptor
- **Clean Separation**: Helper functions in `get_next_line_utils.c` keep the code organized

### Key Functions

| Function | Purpose |
|----------|---------|
| `get_next_line()` | Main function that orchestrates reading and returning lines |
| `read_the_line()` | Extracts the first line from the accumulated string |
| `remove_first_line()` | Removes the returned line from the static buffer |
| `ft_strjoin()` | Concatenates the buffer with newly read content |
| `ft_strchr()` | Searches for the newline character |

## Resources

### Documentation
- [read() man page](https://man7.org/linux/man-pages/man2/read.2.html)
- [Static Variables in C](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File Descriptors](https://en.wikipedia.org/wiki/File_descriptor)

### AI Usage
AI assistance was used for:
- Code review and identifying potential memory leaks
- Suggesting optimizations for the functions
- Generating this README documentation

All core logic and implementation were written manually as part of the learning process.

## Files

| File | Description |
|------|-------------|
| `get_next_line.c` | Main function implementation |
| `get_next_line_utils.c` | Helper functions (strlen, strchr, strdup, strjoin) |
| `get_next_line.h` | Header file with prototypes and includes |

## Author

- **borabi** - 42 Student

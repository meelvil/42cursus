*This project has been created as part of the 42 curriculum by mbou-ani.*

---
# Description
---

During the **get_next_line** project, we needed to create a function that would return a complete line read from a file descriptor.

```c
char	*get_next_line(int fd);
```

Each call returns the **next line** of the file, so calling it in a loop reads the whole content, one line at a time. The returned line includes its terminating `\n`, except for the last line of a file that doesn't end with one. The function returns `NULL` when there is nothing left to read, or if an error occurs. Every returned line is allocated with `malloc`, so the caller has to `free` it.

The amount of bytes asked to each `read` call is set by `BUFFER_SIZE`, which can be chosen at compilation (`-D BUFFER_SIZE=n`) and defaults to `14`.

**Example :** with a file containing `Hello\nWorld` (no final newline)

|Call|Returned line|
|---|---|
|1st `get_next_line(fd)` |`"Hello\n"` |
|2nd `get_next_line(fd)` |`"World"` |
|3rd `get_next_line(fd)` |`NULL` (end of file) |

> Here are the functions used in the project :

| Function name | File | Description |
| :---: | :---: | --- |
| **get_next_line** | `get_next_line.c` | Checks the arguments, then returns the next line of the file descriptor |
| **fill_read** | `get_next_line.c` | Reads and appends to the static string until it contains a `\n`, or until there is nothing left to read |
| **extract_lines** | `get_next_line.c` | Copies the first line of the static string, `\n` included |
| **keep_rest** | `get_next_line.c` | Keeps what comes after that line for the next call |
| **free_all** | `get_next_line.c` | Frees two pointers and returns `NULL` |
| **ft_strlen** | `get_next_line_utils.c` | Returns the length of a string (`0` for a `NULL` pointer) |
| **ft_strchr** | `get_next_line_utils.c` | Finds the first occurrence of a character in a string |
| **ft_substr** | `get_next_line_utils.c` | Returns an allocated copy of a part of a string |
| **ft_strjoin** | `get_next_line_utils.c` | Returns the concatenation of two strings and frees the first one |

---

**Why did I choose this coding method rather than something else ?**

A single `read` can stop in the middle of a line, or go past its end. The extra characters can't be lost, so I store them in a **static variable**, which keeps its value between two calls.
The work is split in **three steps** : `fill_read` reads until a full line is available, `extract_lines` copies that line, and `keep_rest` saves what is left. This keeps every function short (in line with the Norm) and easy to test on its own.
Reading stops as soon as a `\n` is found, so the function doesn't load the whole file before returning the first line.
This version uses only one static string, so it is meant to read **one file descriptor at a time**.

# Instructions
---

The project is delivered with every *.c* file uncompiled and the *.h* file. The compilation can only be done with a proper main function.

To use the function in your own program, include the header and link the archive :

TXT File :

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(int argc, char *argv[])
{
	char	*output;
	int		fd;
	int		i;

	if (argc < 2)
		return (0);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	i = 1;
	while (1)
	{
		output = get_next_line(fd);
		if (!output)
			break ;
		printf("appel %d : %s", i, output);
		free(output);
		i++;
	}
	close(fd);
	return (0);
}
```
STDIN : 

```c
#include "get_next_line.h"
#include <stdio.h>

int	main(void)
{
	char	*line;

	while ((line = get_next_line(0)))
	{
		printf("%s", line);
		free(line);
	}
	return (0);
}
```


```bash
cc -Wall -Wextra -Werror *.c -o test
./test "file.txt"
```

# Resources
---

- `man 2 read` : the system call used to fill the buffer, and the meaning of its return value (bytes read, `0` at end of file, `-1` on error).
- `man 2 open` / `man 2 close` : how to get a file descriptor to test the function, and release it.
- `man 3 malloc` : how `malloc` and `free` work, since every returned line is allocated.
- Static variables in C : storage duration, and why a static variable keeps its value between two calls.
- **AI usage :** AI was used to help me understand much better every man pages. I also used it in order to take notes from what I did at the end of every coding sessions, so I knew what would need to be fixed everytime, and from where to start. The code itself was written by me. AI was also used to help me write the *Description* and *Resources* sections of this README.

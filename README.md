*This project has been created as part of the 42 curriculum by ymaati.*

# Description

The get_next_line function Reads from a file descriptor and return the first line it encoutners with its \n, the full text in the case it does not have a \n or NULL on error or EOF. 

The main purpose from the project is to teach how to use The **read** function, understand file discriptors and how files works. in addition to proper memory managment, error handling and problem solving through limiting the student to 10 functions at maximum. 

# Instructions
### Compilation

Compile the mandatory files with your test main.c and -D BUFFER_SIZE=`<nb>`:
```

cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```
Compile the bonus files:
```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c -o gnl_bonus
```
### Usage Example
```
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("text.txt", O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```
## The algorithm

My implementation of get_next_line uses structs and a singly linked list by reading the file in chunks and giving every chunk a node, and if a chunk was to hold a new line or multiple the string is cut to the new line and is given its own node. setting the head as the start of the linked list and the tail the last added node, and joins every node up to the one containing the new line and returns it.

the project was created this way in both parts that i wanted to get more practice with structs and linked lists and to optimize my work, by leaving the allocation to the end i skip the part where i keep appending new strings to an existing one, and by having a struct that contians the tail of the linked list i can add a node to the end of the linked list without iterating through it every time as well as allow for only one static variable.

### bonus part
Through the method used in the mandetory part there was very little to change to handle the bonus as i worked on the mandetory part with the bonus in mind, by changing the queue into a linked list that held the fd and its head and tail,i was able to simply iterate through the queue to find the stash for that fd.

#### Mandatory Architecture
get_next_line relays on the header file get_next_line.h to provide the declaration of helper functions,BUFFER_SIZE definition and type alias of the used structs.

The helper functions used are and are for: 
- **check_nl** checks if the passed string contains a new line and returns its index or -1 when no new line can be found.
- **ft_strndup** takes a len and a string and returns an allocated duplicate of the string up to len.
- **clear_stash** frees the entire linked list stash and set the queue head and tail to `NULL`.
- **add_node** create a new node, set its has_nl and str and add it to the queue.
- **line_len** Count the lenght of a line and return it.
- **pop_head** removes and free's the head node and returns the string inside it.
- **extract_line** move through the queue allocation a string that is a combination of all the strings inside up to the new line.
- **process_chunks** process chunks to look for new lines and create a node for each chunk or for each new line and returns 1 on finding a new line or 0 if it doesn't contain any.
- **read_until_nl** continues to read and proccess chunks untill it finds a new line returning 1 on success and 0 on failure.
### Bonus Architecture

get_next_line_bonus is very similar to get_next_line with a small difference in the helper functions 2 more functions were added 2 were removed with minor modifications to the main get_next_line function and the process_chunk function.


- **clear_stash** Removed.
- **check_nl** Removed.
- **process_chunk** with check_nl removed the function now iterates through the str to find the nl within it self.
- **ft_get_queue** returns the linked list for the fd or create a new queue item when it doesnt find it .
- **remove_fd_queue** clears the queue node and the full stash linked list on error or EOF.

# Resources 
- [GEEKS static variables](https://www.geeksforgeeks.org/c/static-variables-in-c/)
- [tutorial point static keyworld](https://www.tutorialspoint.com/cprogramming/c_static_keyword.htm)
- [tutorial point strage classes](https://www.tutorialspoint.com/cprogramming/c_storage_classes.htm)
### AI usage

	AI tools were used in the Research, Proof reading and understanding the some of incounterd bugs during the devolopement of this project.
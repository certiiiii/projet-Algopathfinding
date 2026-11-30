#include <stdio.h>
#include <stdlib.h>
#include "library.h"

/* Print the path from start to end (find_path must be called before) */
void print_path(node *start)
{
    node *current = start;

    printf("pathfinding:\n");
    while (current != NULL) {
        printf("%d", (*current).id);
        current = (*current).previous;
        if (current != NULL)
            printf(" ");
    }
    printf("\n");
}

/* Print the result. nodes: all the nodes of the file. */
/* links: the number of links of the path. */
void print_result(node **nodes, node **lost, node *start, node *end)
{
    int lost_size = count_nodes(lost);

    printf("nodes: %d\n", count_nodes(nodes));
    printf("links: %d\n", count_path_links(start));
    printf("start: %d\n", (*start).id);
    printf("end: %d\n", (*end).id);
    if (lost_size > 0) {
        printf("unconnected nodes:\n");
        print_ids(lost, lost_size);
    }
    print_path(start);
}

/*Find the path, then print the result.
The unconnected nodes are searched first, because the path search
must be the last one to set previous.*/
Error run(node **nodes)
{
    node *start = find_role(nodes, START_NODE);
    node *end = find_role(nodes, END_NODE);
    node **lost = get_unconnected_nodes(nodes, count_nodes(nodes), start);
    Error error = MEMORY_ERROR;

    if (lost != NULL)
        error = find_path(start, end);
    if (error == NO_ERROR)
        print_result(nodes, lost, start, end);
    free(lost);
    return error;
}

/* Show the error on the screen (stderr). The exit code is still returned. */
void print_error(Error error)
{
    char *messages[] = {
        "",
        "FILE_NOT_FOUND: cannot open the file",
        "NO_START_NODE: no start node in the file",
        "NO_END_NODE: no end node in the file",
        "BAD_FILE_FORMAT: no nodes or links section in the file",
        "NO_PATH: no path between start and end",
        "MEMORY_ERROR: not enough memory"
    };

    if (error != NO_ERROR)
        fprintf(stderr, "%s\n", messages[error]);
}

int main(int argc, char **argv)
{
    node **nodes;
    Error error;

    if (argc != 2)
        return FILE_NOT_FOUND;
    nodes = init_node(argv[1]);
    if (nodes == NULL) {
        print_error(error_code);
        return error_code;
    }
    error = run(nodes);
    free_nodes(nodes);
    print_error(error);
    return error;
}

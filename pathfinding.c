#include <stdio.h>
#include <stdlib.h>
#include "library.h"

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

void print_result(node **nodes, node **lost, node *start, node *end)
{
    int size = count_nodes(nodes);
    int lost_size = count_nodes(lost);

    printf("nodes: %d\n", size - lost_size);
    printf("links: %d\n",
        count_links(nodes, size) - count_links(lost, lost_size));
    printf("start: %d\n", (*start).id);
    printf("end: %d\n", (*end).id);
    if (lost_size > 0) {
        printf("unconnected nodes:\n");
        print_ids(lost, lost_size);
    }
    print_path(start);
}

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

int main(int argc, char **argv)
{
    node **nodes;
    Error error;

    if (argc != 2)
        return FILE_NOT_FOUND;
    nodes = init_node(argv[1]);
    if (nodes == NULL)
        return error_code;
    error = run(nodes);
    free_nodes(nodes);
    return error;
}

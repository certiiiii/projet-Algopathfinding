#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

#define LINE_SIZE 1024
Error error_code = NO_ERROR;

/* Make the array big enough for needed elements */
/* Return the new array or NULL if there is no memory */
node **make_room(node **array, int needed, int *max)
{
    node **bigger;
    int new_max = *max;

    if (needed <= *max)
        return array;
    while (new_max < needed){
        if (new_max != 0)
            new_max = new_max * 2;
        else
            new_max = 8;
    }
    bigger = realloc(array, sizeof(node *) * new_max);
    if (bigger == NULL)
        return NULL;
    *max = new_max;
    return bigger;
}

/*
Add a node at the end of the list.
The list always ends with NULL, so we can count or free its
nodes without knowing its size (count_nodes, free_nodes).
Return 1 if it works, 0 if there is not enough memory.
*/
int list_add(List *list, node *item)
{
    node **bigger = make_room((*list).nodes, (*list).count + 2,
        &(*list).max);

    if (bigger == NULL)
        return 0;
    (*list).nodes = bigger;
    (*list).nodes[(*list).count++] = item;
    (*list).nodes[(*list).count] = NULL;
    return 1;
}

/* Add a link from one node to another one */
int add_neighbor(node *from, node *to)
{
    node **bigger = make_room((*from).links, (*from).link_count + 1,
        &(*from).link_max);

    if (bigger == NULL)
        return 0;
    (*from).links = bigger;
    (*from).links[(*from).link_count++] = to;
    return 1;
}

/* Remove the seen mark of the nodes of the list, then free the list */
void clear_list(List *list)
{
    node **nodes = list->nodes;
    int i;

    for (i = 0; i < (*list).count; i++)
        (*nodes[i]).seen = 0;
    free(nodes);
    (*list).nodes = NULL;
    (*list).count = 0;
    (*list).max = 0;
}

/* Sort and search */
int compare_nodes(const void *a, const void *b)
{
    node *first = *(node **)a;
    node *second = *(node **)b;

    if ((*first).id < (*second).id)
        return -1;
    return (*first).id > (*second).id;
}

/* Sort the nodes of the list by id */
void sort_nodes(List *list)
{
    if ((*list).count > 0)
        qsort((*list).nodes, (*list).count, sizeof(node *), compare_nodes);
}

/* Search a node with its id. The nodes must be sorted by id */
node *find_node(List *list, int id)
{
    node **nodes = list->nodes;
    int left = 0;
    int right = list->count - 1;
    int middle;

    while (left <= right) {
        middle = (left + right) / 2;
        if ((*nodes[middle]).id == id)
            return nodes[middle];
        if ((*nodes[middle]).id < id)
            left = middle + 1;
        else
            right = middle - 1;
    }
    return NULL;
}

/* Return the first node that has this role (START_NODE or END_NODE) */
node *find_role(node **nodes, int role)
{
    int i;

    for (i = 0; nodes != NULL && nodes[i] != NULL; i++) {
        if ((*nodes[i]).role & role)
            return nodes[i];
    }
    return NULL;
}

/* Reading of the file */
/* Remove the spaces and the end of line at the start and at the end */
char *trim_line(char *line)
{
    size_t length = strlen(line);

    while (length > 0 && strchr(" \t\r\n", line[length - 1]) != NULL)
        line[--length] = '\0';
    while (*line != '\0' && strchr(" \t\r\n", *line) != NULL)
        line++;
    return line;
}

/* Create a node from a line like "12" and add it to the list */
Error add_node(List *list, State *state, char *line)
{
    node *new_node;
    int id;

    if (sscanf(line, "%d", &id) != 1)
        return BAD_FILE_FORMAT;
    new_node = calloc(1, sizeof(node));
    if (new_node != NULL) {
        (*new_node).id = id;
        (*new_node).role = (*state).role;
        (*state).role = 0;
        if (list_add(list, new_node))
            return NO_ERROR;
    }
    free(new_node);
    return MEMORY_ERROR;
}

/* Link two nodes from a line like "1-2". The link goes both ways. */
Error add_link(List *list, char *line)
{
    node *first;
    node *second;
    int first_id;
    int second_id;

    if (sscanf(line, "%d - %d", &first_id, &second_id) != 2)
        return BAD_FILE_FORMAT;
    first = find_node(list, first_id);
    second = find_node(list, second_id);
    if (first == NULL || second == NULL)
        return BAD_FILE_FORMAT;
    if (!add_neighbor(first, second))
        return MEMORY_ERROR;
    if (first != second && !add_neighbor(second, first))
        return MEMORY_ERROR;
    return NO_ERROR;
}

/* A line that starts with # : change the section, or remember that  */
/* the next node is the start or the end */
Error read_header(List *list, State *state, char *line)
{
    Section section = state->section;

    if (strcmp(line, "#links") == 0 && section == NODES_SECTION) {
        (*state).section = LINKS_SECTION;
        sort_nodes(list);
        return NO_ERROR;
    }
    if (strcmp(line, "#nodes") == 0 && section == NO_SECTION)
        (*state).section = NODES_SECTION;
    else if (section == NODES_SECTION && strcmp(line, "#start") == 0)
        (*state).role = START_NODE;
    else if (section == NODES_SECTION && strcmp(line, "#end") == 0)
        (*state).role = END_NODE;
    else
        return BAD_FILE_FORMAT;
    return NO_ERROR;
}

/* Read one line of the file (the line is already trimmed) */
Error read_line(List *list, State *state, char *line)
{
    if (*line == '#')
        return read_header(list, state, line);
    if (*line == '\0')
        return NO_ERROR;
    if ((*state).section == NODES_SECTION)
        return add_node(list, state, line);
    if ((*state).section == LINKS_SECTION)
        return add_link(list, line);
    return BAD_FILE_FORMAT;
}

/* The file needs the 2 sections, a start node and an end node */
Error check_file(List *list, State *state)
{
    if ((*state).section != LINKS_SECTION)
        return BAD_FILE_FORMAT;
    if (find_role((*list).nodes, START_NODE) == NULL)
        return NO_START_NODE;
    if (find_role((*list).nodes, END_NODE) == NULL)
        return NO_END_NODE;
    return NO_ERROR;
}

Error read_file(FILE *file, List *list)
{
    char text[LINE_SIZE];
    State state = {NO_SECTION, 0};
    Error error = NO_ERROR;

    while (error == NO_ERROR && fgets(text, LINE_SIZE, file))
        error = read_line(list, &state, trim_line(text));
    if (error == NO_ERROR)
        error = check_file(list, &state);
    return error;
}

/* Memory */
int count_nodes(node **nodes)
{
    int count = 0;

    while (nodes != NULL && nodes[count] != NULL)
        count++;
    return count;
}

/* Free an array of nodes that ends with NULL */
void free_nodes(node **nodes)
{
    for (int i = 0; nodes != NULL && nodes[i] != NULL; i++) {
        free((*nodes[i]).links);
        free(nodes[i]);
    }
    free(nodes);
}

/* Return all the nodes (sorted by id, the array ends with NULL). */
/* If something is wrong, return NULL and put the reason in error_code. */
node **init_node(char *filename)
{
    FILE *file = fopen(filename, "r");
    List list = {NULL, 0, 0};

    if (file == NULL) {
        error_code = FILE_NOT_FOUND;
        return NULL;
    }
    error_code = read_file(file, &list);
    fclose(file);
    if (error_code != NO_ERROR) {
        free_nodes(list.nodes);
        return NULL;
    }
    return list.nodes;
}

/* Search in the graph */
/* Add at the end of the list the neighbors that are not seen yet */
int visit_neighbors(List *list, node *current)
{
    node **links = current->links;
    int count = current->link_count;
    node *next;
    int i;

    for (i = 0; i < count; i++) {
        next = links[i];
        if (!(*next).seen) {
            if (!list_add(list, next))
                return 0;
            (*next).seen = 1;
            (*next).previous = current;
        }
    }
    return 1;
}

/*
Find all the nodes connected to start and put them in the list.
Each node we visit is marked as seen, so we never visit it twice.
Each node also remembers in previous the node we came from.
Return 1 if it works, 0 if there is not enough memory.
*/
int explore(node *start, List *list)
{
    int position = 0;

    (*start).previous = NULL;
    if (!list_add(list, start))
        return 0;
    (*start).seen = 1;
    while (position < (*list).count) {
        if (!visit_neighbors(list, (*list).nodes[position])) {
            clear_list(list);
            return 0;
        }
        position++;
    }
    return 1;
}

void print_ids(node **nodes, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        if (i > 0)
            printf(" ");
        printf("%d", (*nodes[i]).id);
    }
    printf("\n");
}

/* Print the id of the nodes connected to start, each id only one time */
void display_nodes(node *start)
{
    List connected = {NULL, 0, 0};

    if (start == NULL || !explore(start, &connected))
        return;
    sort_nodes(&connected);
    print_ids(connected.nodes, connected.count);
    clear_list(&connected);
}

/*Return the nodes that are not connected to head.
The array ends with NULL. It is empty if all nodes are connected.
Return NULL only if there is not enough memory.
*/
node **get_unconnected_nodes(node **nodes, int size, node *head)
{
    List connected = {NULL, 0, 0};
    List result = {calloc(1, sizeof(node *)), 0, 1};
    int ok = result.nodes != NULL && explore(head, &connected);
    int i;

    for (i = 0; i < size && ok; i++) {
        if (!(*nodes[i]).seen)
            ok = list_add(&result, nodes[i]);
    }
    clear_list(&connected);
    if (!ok) {
        free(result.nodes);
        return NULL;
    }
    return result.nodes;
}
/*Search the shortest path from start to end.
Then follow previous from start to read the path.
Return NO_PATH if there is no way.
*/
Error find_path(node *start, node *end)
{
    List reached = {NULL, 0, 0};
    int found;

    if (!explore(end, &reached))
        return MEMORY_ERROR;
    found = (*start).seen;
    clear_list(&reached);
    if (!found)
        return NO_PATH;
    return NO_ERROR;
}

/* Count the links of the path: from start, follow previous to the end */
int count_path_links(node *start)
{
    node *current = start;
    int total = 0;

    while ((*current).previous != NULL) {
        total++;
        current = (*current).previous;
    }
    return total;
}

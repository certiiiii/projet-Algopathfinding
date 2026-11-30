#ifndef LIBRARY_H
#define LIBRARY_H
#include <stdio.h>

#define NO_ERROR 0
#define START_NODE 1a
#define END_NODE 2

/*Error codes :
The program returns NO_START_NODE(2) when no node is preceded by #start,
and NO_END_NODE(3) when no node is preceded by #end.
The file must have its two sections #nodes and #links.
Otherwise, the code is 4 (BAD_FILE_FORMAT).*/
typedef enum {
    FILE_NOT_FOUND = 1,
    NO_START_NODE = 2,
    NO_END_NODE = 3,
    BAD_FILE_FORMAT = 4,
    NO_PATH = 5,
    MEMORY_ERROR = 6
} Error;

/*
A node of the graph. The links go both ways.
role: START_NODE, END_NODE or 0 for a normal node.
seen and previous are used to search in the graph.
*/
typedef struct n {
    int id;
    struct n **links;
    int link_count;
    int link_max;
    int role;
    int seen;
    struct n *previous;
} Node;

typedef Node node;

/* An array of nodes that can grow. It always ends with NULL. */
typedef struct {
    node **nodes;
    int count;
    int max;
} List;

/* Which part of the file we are reading */
typedef enum {
    NO_SECTION,
    NODES_SECTION,
    LINKS_SECTION
} Section;

/* What we know while we read the file */
typedef struct {
    Section section;
    int role;
} State;

/* The error found by init_node (init_node can only return NULL) */
extern Error error_code;

/* Arrays that grow */
node **make_room(node **array, int needed, int *max);
int list_add(List *list, node *item);
int add_neighbor(node *from, node *to);
void clear_list(List *list);

/* Sort and search */
int compare_nodes(const void *a, const void *b);
void sort_nodes(List *list);
node *find_node(List *list, int id);
node *find_role(node **nodes, int role);

/* Reading of the file */
char *trim_line(char *line);
Error add_node(List *list, State *state, char *line);
Error add_link(List *list, char *line);
Error read_header(List *list, State *state, char *line);
Error read_line(List *list, State *state, char *line);
Error check_file(List *list, State *state);
Error read_file(FILE *file, List *list);

node **init_node(char *filename);
void display_nodes(node *start);
node **get_unconnected_nodes(node **nodes, int size, node *head);

/* Search in the graph */
int visit_neighbors(List *list, node *current);
int explore(node *start, List *list);
Error find_path(node *start, node *end);

/* Counting, printing and memory */
int count_nodes(node **nodes);
int count_path_links(node *start);
void print_ids(node **nodes, int count);
void free_nodes(node **nodes);

#endif

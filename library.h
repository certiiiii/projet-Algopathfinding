#ifndef LIBRARY_H
#define LIBRARY_H

#define LINE_SIZE 1024
#define NO_ERROR 0
#define UNCONNECTED_LABEL "unconnected nodes:"

typedef enum {
    FILE_NOT_FOUND = 1,
    NO_START_NODE = 2,
    NO_END_NODE = 3,
    BAD_FILE_FORMAT = 4,
    NO_PATH = 5,
    MEMORY_ERROR = 6
} Error;

typedef struct n {
    int id;
    struct n **links;
    int link_count;
    int link_capacity;
    int visited;
    int marked;
    struct n *parent;
} Node;

typedef struct {
    node **items;
    int count;
    int capacity;
} NodeList;

typedef struct {
    NodeList nodes;
    int link_count;
    int start_id;
    int end_id;
    node *start;
    node *end;
} Graph;

node **init_node(char *filename);
void display_nodes(node *start);
node **get_unconnected_nodes(node **nodes, int size, node *head);

#endif

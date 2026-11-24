#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"
  
#define LINE_SIZE 1024

int list_add(List *list, node *item)
{
    node **bigger
    if (bigger == NULL)
        return 0;
    (*list).nodes = bigger;
    (*list).nodes[(*list).count++] = item;
    (*list).nodes[(*list).count] = NULL;
    return 1;
}

int add_neighbor(node *from, node *to)
{
    node **bigger
    if (bigger == NULL)
        return 0;
    (*from).links = bigger;
    (*from).links[(*from).link_count++] = to;
    return 1;
}

int compare_nodes(const void *a, const void *b)
{
    node *first = *(node **)a;
    node *second = *(node **)b;

    if ((*first).id < (*second).id)
        return -1;
    return (*first).id > (*second).id;
}

void sort_nodes(List *list)
{
    if ((*list).count > 0)
        qsort((*list).nodes, (*list).count, sizeof(node *), compare_nodes);
}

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

node *find_role(node **nodes, int role)
{
    int i;

    for (i = 0; nodes != NULL && nodes[i] != NULL; i++) {
        if ((*nodes[i]).role & role)
            return nodes[i];
    }
    return NULL;
}

Error add_node(List *list, State *state, char *line)
{
    node *new_node;
    int id;

    if (sscanf(line, "%d", &id) != 1)/*recherche de sscanf pour lire des données, en gros celles du fichier du prof*/
        return BAD_FILE_FORMAT;
    new_node = calloc(1, sizeof(node));/*pour cette fonction (add_node) c est claude qui me l a faite, je suis pas bien renseignée sur calloc*/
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


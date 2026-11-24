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

/*
 * slist.c - SList ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Define the node and list types here. A common choice:
 *
 *     typedef struct Node {
 *         void        *item;
 *         struct Node *next;
 *     } Node;
 *
 *     struct SList {
 *         Node  *head;   first node, or NULL when empty
 *         Node  *tail;   last node, so push_back and back are O(1)
 *         size_t size;   so size is O(1)
 *     };
 *
 * Invariants to keep after every operation:
 *   - size == 0  <=>  head == NULL  <=>  tail == NULL
 *   - tail->next == NULL
 *   - following next from head reaches tail after size - 1 steps
 *
 * Callers never see these definitions, so you can change them without
 * changing slist.h or the tests.
 */
 
#include "slist.h"

#include <stdlib.h>


typedef struct Node {
    void        *item;   /* the caller's pointer; we never free it */
    struct Node *next;   /* next node, or NULL at the end */
} Node;

struct SList {
    Node  *head;   /* first node, or NULL when empty */
    Node  *tail;   /* last node, so push_back is O(1) */
    size_t size;
};
/* TODO: define Node and struct SList. */
        
/* ---- lifecycle ---------------------------------------------------------- */

SList *slist_create(void)
{
    SList *l = malloc(sizeof *l);
    if (l == NULL)
        return NULL;          /* contract: NULL if allocation fails */
    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
    return l;
}
void slist_destroy(SList *l)
{
    if (l == NULL)
        return;
    Node *node = l->head;
    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }
    free(l);
}

/* ---- adding ------------------------------------------------------------- */


    /* TODO */
SListStatus slist_push_front(SList *l, void *item)
{
    if (l == NULL)
        return SLIST_ERR_NULL;      

    Node *n = malloc(sizeof *n);   
    if (n == NULL)
        return SLIST_ERR_NOMEM;     

    n->item = item;                 
    n->next = l->head;              
    l->head = n;                    

    if (l->tail == NULL)            
        l->tail = n;

    l->size++;                      
    return SLIST_OK;
}


SListStatus slist_push_back(SList *l, void *item)
{
    if (l == NULL)
        return SLIST_ERR_NULL;      

    Node *n = malloc(sizeof *n);    
    if (n == NULL)
        return SLIST_ERR_NOMEM;    

    n->item = item;                 
    n->next = NULL;                 

    if (l->tail == NULL)            
        l->head = n;
    else                            
        l->tail->next = n;

    l->tail = n;                   
    l->size++;                      
    return SLIST_OK;
}

SListStatus slist_insert(SList *l, size_t index, void *item)
{
    if (l == NULL)
        return SLIST_ERR_NULL;          /* 1. no list */
    if (index > l->size)
        return SLIST_ERR_INDEX;         /* 2. past the end; list unchanged */

    if (index == 0)
        return slist_push_front(l, item);   
    if (index == l->size)
        return slist_push_back(l, item);   

    Node *n = malloc(sizeof *n);        
    if (n == NULL)
        return SLIST_ERR_NOMEM;
    n->item = item;

    Node *prev = l->head;               
    for (size_t i = 0; i < index - 1; i++)
        prev = prev->next;

    n->next = prev->next;               
    prev->next = n;                    

    l->size++;
    return SLIST_OK;
}

/* ---- removing ----------------------------------------------------------- */

SListStatus slist_pop_front(SList *l, void **out)
{
    if (l == NULL || out == NULL)
        return SLIST_ERR_NULL;     
    if (l->head == NULL)
        return SLIST_ERR_EMPTY;     

    Node *n = l->head;              
    *out = n->item;                 
    l->head = n->next;              

    if (l->head == NULL)            
        l->tail = NULL;             

    free(n);                      
    l->size--;
    return SLIST_OK;
}

SListStatus slist_pop_back(SList *l, void **out)
{
    if (l == NULL || out == NULL)
        return SLIST_ERR_NULL;
    if (l->head == NULL)
        return SLIST_ERR_EMPTY;

    if (l->head == l->tail)         /* only one node: same as pop_front */
        return slist_pop_front(l, out);

    Node *prev = l->head;           
    while (prev->next != l->tail)
        prev = prev->next;

    *out = l->tail->item;           
    free(l->tail);                
    prev->next = NULL;             
    l->tail = prev;                 
    l->size--;
    return SLIST_OK;
}

SListStatus slist_remove(SList *l, size_t index, void **out)
{
    if (l == NULL || out == NULL)
        return SLIST_ERR_NULL;
    if (index >= l->size)
        return SLIST_ERR_INDEX;

    if (index == 0)
        return slist_pop_front(l, out);

    Node *prev = l->head;
    for (size_t i = 0; i < index - 1; i++)
        prev = prev->next;

    Node *n = prev->next;
    *out = n->item;
    prev->next = n->next;

    if (n == l->tail)
        l->tail = prev;

    free(n);
    l->size--;
    return SLIST_OK;
}

void slist_clear(SList *l)
{
    if (l == NULL)
        return;

    Node *node = l->head;
    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }

    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
}


/* ---- reading and replacing ---------------------------------------------- */

SListStatus slist_front(const SList *l, void **out)
{
    if (l == NULL || out == NULL)
        return SLIST_ERR_NULL;
    if (l->head == NULL)
        return SLIST_ERR_EMPTY;

    *out = l->head->item;
    return SLIST_OK;
}

SListStatus slist_back(const SList *l, void **out)
{
    if (l == NULL || out == NULL)
        return SLIST_ERR_NULL;
    if (l->tail == NULL)
        return SLIST_ERR_EMPTY;

    *out = l->tail->item;
    return SLIST_OK;
}

SListStatus slist_get(const SList *l, size_t index, void **out)
{
    if (l == NULL || out == NULL)
        return SLIST_ERR_NULL;
    if (index >= l->size)
        return SLIST_ERR_INDEX;

    Node *n = l->head;
    for (size_t i = 0; i < index; i++)
        n = n->next;

    *out = n->item;
    return SLIST_OK;
}

SListStatus slist_set(SList *l, size_t index, void *item)
{
    if (l == NULL)
        return SLIST_ERR_NULL;
    if (index >= l->size)
        return SLIST_ERR_INDEX;

    Node *n = l->head;
    for (size_t i = 0; i < index; i++)
        n = n->next;

    n->item = item;
    return SLIST_OK;
}

/* ---- searching and traversal -------------------------------------------- */

SListStatus slist_find(const SList *l, const void *key, SListCompare cmp,
                       size_t *index)
{
    if (l == NULL || index == NULL)
        return SLIST_ERR_NULL;

    size_t i = 0;
    for (Node *n = l->head; n != NULL; n = n->next, i++) {
        int match = (cmp == NULL) ? (n->item == key)
                                  : (cmp(n->item, key) == 0);
        if (match) {
            *index = i;
            return SLIST_OK;
        }
    }
    return SLIST_ERR_NOT_FOUND;
}

SListStatus slist_foreach(const SList *l, SListVisit visit, void *ctx)
{
    if (l == NULL || visit == NULL)
        return SLIST_ERR_NULL;

    for (Node *n = l->head; n != NULL; n = n->next)
        visit(n->item, ctx);

    return SLIST_OK;
}

void slist_reverse(SList *l)
{
    if (l == NULL)
        return;

    Node *prev = NULL;
    Node *curr = l->head;
    l->tail = l->head;

    while (curr != NULL) {
        Node *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    l->head = prev;
}

/* ---- size --------------------------------------------------------------- */

size_t slist_size(const SList *l)
{
    if (l == NULL)
    return 0;
        return l->size;
}

bool slist_is_empty(const SList *l)
{
    return slist_size(l) == 0;
}

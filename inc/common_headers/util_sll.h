/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 *
 * Description: List library interface with singly-linked lists with head and tail pointers.
 * Author: @CompanyNameTag
 * History:
 * 2025-01-09, Create file.
 */

#ifndef UTIL_SLL_H
#define UTIL_SLL_H

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

typedef struct util_sll_item {
    struct util_sll_item *next;
} util_sll_item;

typedef struct util_sll {
    util_sll_item *head;
    util_sll_item *tail;
} util_sll;


void util_sll_append(util_sll *queue, util_sll_item *item);


void util_sll_add_front(util_sll *queue, util_sll_item *item);


void util_sll_add_after(util_sll *queue, util_sll_item *ref_item, util_sll_item *item);


void util_sll_add_before(util_sll *queue, const util_sll_item *ref_item, util_sll_item *item);


void *util_sll_take_head(util_sll *queue);


void util_sll_remove(util_sll *queue, util_sll_item *item);

/**
 * Macro to iterate over all the elements of a util_sll list, can not free node in iterate
 * @param list          Pointer to util_sll list to walk along.
 * @param iterator      Pointer to util_sll_item to use as the list iterator.
 * @param type          Type of items that the list contains.
 */
#define util_sll_for_all(list, iterator, type) \
    for ((iterator) = (type*)((uintptr_t)(((util_sll_item*)(list)->head))); \
         (iterator) != NULL; \
         (iterator) = (type*)((uintptr_t)(((util_sll_item*)((uintptr_t)(iterator)))->next)))

/**
 * Macro to iterate over all the elements of a util_sll list, can free node in iterate
 * @param list          Pointer to util_sll list to walk along.
 * @param iterator      Pointer to util_sll_item to use as the list iterator.
 * @param backup        Pointer to util_sll_item to backup iterator, if iterator is freed.
 * @param type          Type of items that the list contains.
 */
#define util_sll_for_all_safe(list, iterator, backup, type) \
    for ((iterator) = (type*)((uintptr_t)((util_sll_item*)(list)->head)), \
         (backup) = \
         (((iterator) == NULL) ? NULL : (type*)((uintptr_t)(((util_sll_item*)((uintptr_t)(iterator)))->next))); \
         (iterator) != NULL; \
         (iterator) = (backup), (backup) = \
         ((iterator) == NULL) ? NULL :(type*)((uintptr_t)(((util_sll_item*)((uintptr_t)(iterator)))->next)))

#define util_sll_for_every(list, iterator, type) \
    type *iterator = EXT_NULL; \
    for ((iterator) = (type*)(((util_sll_item*)(list)->head)); \
         (iterator) != NULL; \
         (iterator) = (type*)(((util_sll_item*)(iterator))->next))

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif

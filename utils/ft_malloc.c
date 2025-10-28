/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbouyi <mbouyi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 16:18:47 by mbouyi            #+#    #+#             */
/*   Updated: 2025/10/25 16:56:43 by mbouyi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_gc_node g_gc;

void gc_init()
{
    g_gc.head = NULL;
}
void *ft_malloc(size_t size)
{
    void *ptr;
    t_gc *node;

    ptr = malloc(size);
    if(!ptr)
        return NULL;
    node = malloc(sizeof(t_gc));
    if(!node)
    {
        free(ptr);
        return NULL;
    }
    node->ptr = ptr;
    node->next = g_gc.head;
    g_gc.head = node;
    return(ptr);
}
void ft_free(void *ptr)
{
    t_gc *curr;
    t_gc *prev;

    if(!ptr)
        return ;
    curr = g_gc.head;
    prev = NULL;
    while(curr)
    {
        if(curr->ptr == ptr)
        {
            if(prev)
                prev->next = curr->next;
            else
                g_gc.head = curr->next;
            free(curr->ptr);
            free(curr);
            return ;
        }
        prev = curr;
        curr = curr->next;
    }
}
void ft_free_all()
{
    t_gc *curr;
    t_gc *next;

    curr = g_gc.head;
    while(curr)
    {
        next = curr->next;
        free(curr->ptr);
        free(curr);
        curr = next;
    }
    g_gc.head = NULL;
}

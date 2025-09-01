#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "abb.h"

struct _s_abb {
    abb_elem elem;
    struct _s_abb *left;
    struct _s_abb *right;
};

static bool elem_eq(abb_elem a, abb_elem b) {
    return a == b;
}

static bool elem_less(abb_elem a, abb_elem b) {
    return a < b;
}

static bool invrep(abb tree) {
    bool res = true;
    if(tree == NULL){
        return true;
    }else if(tree->right != NULL && tree->left == NULL){
        res = invrep(tree->right) && elem_less(tree->elem, tree->right->elem);
        if(!res){
            return res;
        }

    }else if(tree->left != NULL && tree->right == NULL){
        res = invrep(tree->left) && elem_less(tree->left->elem, tree->elem);
        if(!res){
            return res;
        }

    }else if(tree->right != NULL && tree->left != NULL){    
        res = invrep(tree->right) && invrep(tree->left) 
                && elem_less(tree->left->elem, tree->elem)
                && elem_less(tree->elem, tree->right->elem);
        if(!res){
            return res;
        }    
    }

    return true;
}

abb create_node(abb left, abb right, abb_elem e){
    abb newnode = malloc(sizeof(struct _s_abb));
    newnode->left = left;
    newnode->right = right;
    newnode->elem = e;
    assert(!abb_is_empty(newnode));
    return newnode;
}

abb abb_empty(void) {
    abb tree = NULL;

    assert(invrep(tree) && abb_is_empty(tree));
    return tree;
}

abb abb_add(abb tree, abb_elem e) {
    assert(invrep(tree)&& !abb_exists(tree, e));
    if(tree == NULL){
        return create_node(NULL,NULL,e);
    }
    if(elem_less(e, tree->elem)){
        tree->left = abb_add(tree->left, e);
    }else{
        tree->right = abb_add(tree->right, e);
    }
    
    assert(invrep(tree) && abb_exists(tree, e));
    return tree;
}

bool abb_is_empty(abb tree) {
    bool is_empty = (tree==NULL);
    assert(invrep(tree));
    return is_empty;
}

bool abb_exists(abb tree, abb_elem e) {
    bool exists=false;
    assert(invrep(tree));
    if(tree == NULL){
        return false;
    }
    if(tree != NULL){
        exists = abb_exists(tree->left, e)|| abb_exists(tree->right, e) || elem_eq(tree->elem, e);
    }

    return exists;
}

unsigned int abb_length(abb tree) {
    unsigned int length=0u;
    assert(invrep(tree));
    if(tree==NULL){
        length += 0;
    }
    if (tree!=NULL)
        length = abb_length(tree->left) + abb_length(tree->right) + 1u;
    assert(invrep(tree) && (abb_is_empty(tree) || length > 0));
    return length;
}

abb abb_remove(abb tree, abb_elem e) {
    assert(invrep(tree));
    if(tree == NULL){
        return tree;
    }
    if(elem_less(e,tree->elem)){
        tree->left = abb_remove(tree->left, e);
    }else if(elem_less (tree->elem, e)){
        tree->right = abb_remove(tree->right, e);
    } else if(elem_eq(tree->elem, e)){
        if(tree->left == NULL){
            struct _s_abb *pointer= tree->right;
            free(tree);
            return pointer;
        } else if(tree->right == NULL){
            struct _s_abb *pointer2= tree->left;
            free(tree);
            return pointer2;
        }
        tree->elem = abb_min(tree->right);
        tree->right = abb_remove(tree->right, tree->elem);
    }
    assert(invrep(tree) && !abb_exists(tree, e));
    return tree;
}


abb_elem abb_root(abb tree) {
    abb_elem root;
    assert(invrep(tree) && !abb_is_empty(tree));
    root = tree->elem;
    assert(abb_exists(tree, root));
    return root;
}

abb_elem abb_max(abb tree) {
    abb_elem max_e;
    abb current = tree;
    assert(invrep(tree) && !abb_is_empty(tree));
    while (current->right != NULL && current != NULL){
        current = current->right;
    }
    max_e = current->elem;
    assert(invrep(tree) && abb_exists(tree, max_e));
    return max_e;
}

abb_elem abb_min(abb tree) {
    abb_elem min_e;
    abb current = tree;
    assert(invrep(tree) && !abb_is_empty(tree));
    while(current != NULL && current->left !=NULL){
        current = current->left;
    }
    min_e = current->elem;
    assert(invrep(tree) && abb_exists(tree, min_e));
    return min_e;
}

void abb_dump(abb tree) {
    assert(invrep(tree));
    if (tree != NULL) {
        abb_dump(tree->left);
        printf("%d ", tree->elem);
        abb_dump(tree->right);
    }
}

abb abb_destroy(abb tree) {
    assert(invrep(tree));
    if(tree!=NULL){
        abb_destroy(tree->right);
        abb_destroy(tree->left);
        free(tree);
        tree= NULL;
    }
    assert(tree == NULL);
    return tree;
}


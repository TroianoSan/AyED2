#include <assert.h>
#include "dict.h"
#include "key_value.h"
#include <stdlib.h>

struct _node_t {
    dict_t left;
    dict_t right;
    key_t key;
    value_t value;
};

static key_t key_min(dict_t dict);

static bool invrep(dict_t d) {
    bool neutro = true;
    if(d==NULL){
        return true;
    }
    if (d->left != NULL && d->right == NULL){
        neutro = invrep(d->left)
                && key_less(d->left->key, d->key);
        if (!neutro)
            return neutro;
    } else if(d->left == NULL && d->right != NULL){
        neutro = invrep(d->right)
                && key_less(d->key,d->right->key);
        if (!neutro)
            return neutro;
    }else if(d->left != NULL && d->right != NULL){
        neutro = invrep(d->left) && invrep(d->right)
         && key_less(d->key, d->right->key)
         && key_less(d->left->key, d->key);
        if (!neutro)
            return neutro;
    }

    return neutro;
}

static bool dict_is_empty(dict_t d){
    return(d==NULL);
}

dict_t dict_empty(void) {
    dict_t dict = NULL;
    
    return dict;
}

static struct _node_t *create_node(dict_t left, dict_t right, key_t word, value_t def){
    struct _node_t *dict = malloc(sizeof(struct _node_t));
    dict->key = word;
    dict->value = def;
    dict->right = right;
    dict->left = left;

    return dict;
}

dict_t dict_add(dict_t dict, key_t word, value_t def) {
    assert(invrep(dict));
    if(dict == NULL){
        return create_node(NULL, NULL, word, def);
    }
    
    if(key_less(word, dict->key)){
        dict->left = dict_add(dict->left,word,def);
    } else if(key_less(dict->key, word)){
        dict->right = dict_add(dict->right,word,def);
    } else {
        dict->value = key_destroy(dict->value);
        dict->value =def;
    }

    assert(invrep(dict));
    return dict;
}

value_t dict_search(dict_t dict, key_t word) {
    assert(invrep(dict));
    key_t def=NULL;
    if (dict==NULL){
        assert(invrep(dict)&&(def!=NULL) == dict_exists(dict,word));
        return NULL;
    }
    if(dict->key == word){
        def = dict->value;
        assert(invrep(dict)&& (def!=NULL) == dict_exists(dict,word));
        return def;
    } else if(!key_eq(word, dict->key) && (key_less(word,dict->key))){
        def = dict_search(dict->left, word);
    } else if(!key_eq(word, dict->key) && key_less(dict->key, word)){
        def = dict_search(dict->right, word);
    }
    return def;
}

bool dict_exists(dict_t dict, key_t word) {
    assert(invrep(dict));
    if(dict != NULL){
        return dict_exists(dict->left,word) || key_eq(dict->key,word) || dict_exists(dict->right, word);
    }
    return false;
}

unsigned int dict_length(dict_t dict) {
    unsigned int length =1u;
    assert(invrep(dict));
    if(dict == NULL) {
        length += 0;
    }
    if(dict !=NULL){
        length = dict_length(dict->left) + dict_length(dict->right) + length;
    }
    assert(invrep(dict) && (!dict_is_empty(dict) || length > 0));
    return length;
}

dict_t dict_remove(dict_t dict, key_t word) {
    assert(invrep(dict));
    if(dict == NULL){
        return dict;
    }
    if(key_less(dict->key,word)){
        dict->right = dict_remove(dict->right,word);
    } else if (key_less(word,dict->key)){
        dict->left = dict_remove(dict->left,word);
    }else {
        if(dict->left==NULL){
            struct _node_t *pointer =dict->right;
            free(dict);
            return pointer;
        }else if(dict->right==NULL){
            struct _node_t *pointer = dict->left;
            free(dict);
            return pointer;
        }
        dict->key = key_min(dict->right);
        dict->right = dict_remove(dict->right, dict->key);
    }
    assert(invrep(dict) && !dict_exists(dict,word));
    return dict;
}

dict_t dict_remove_all(dict_t dict) {
    assert(invrep(dict));
    if (dict!=NULL){
        dict_remove_all(dict->right);
        dict->value = string_destroy(dict->value);
        dict->key = string_destroy(dict->key);
        dict_remove_all(dict->left);
        free(dict);
        dict=NULL;
    }
    assert(dict==NULL);
    return dict;
}

void dict_dump(dict_t dict, FILE *file) {
    if(dict!=NULL){
        dict_dump(dict->left,file);
        key_dump(dict->key, file);
        printf(" ::: ");
        key_dump(dict->value,file);
        printf("\n");
        dict_dump(dict->right, file);
    }
}

dict_t dict_destroy(dict_t dict) {
    assert(invrep(dict));
    if(dict!=NULL){
        dict_destroy(dict->right);
        dict->value = string_destroy(dict->value);
        dict->key = string_destroy(dict->key);
        dict_destroy(dict->left);
        free(dict);
        dict=NULL;
    }
    return dict;
}


static key_t key_min(dict_t dict){
    key_t min_k;
    assert(invrep(dict) && !dict_is_empty(dict));
    if(dict->left != NULL){
        min_k = key_min(dict->left);
    } else {
        min_k = dict->key;
    }
    assert(invrep(dict) && dict_exists(dict, min_k));
    return min_k;
}






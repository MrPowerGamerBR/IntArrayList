#ifndef INTARRAYLIST_INT_ARRAY_LIST_H
#define INTARRAYLIST_INT_ARRAY_LIST_H

typedef struct {
    int size;
    int allocated_size;
    int* list;
} IntArrayList;

typedef struct {
    IntArrayList* list;
    int current_index;
} IntArrayListIterator;

IntArrayList* create_int_array_list(int initial_size);
void add_to_int_array_list(IntArrayList* list, int value);
int index_of_int_array_list(IntArrayList* list, int value);
bool remove_from_int_array_list(IntArrayList* list, int value);
void delete_int_array_list(IntArrayList* list);
void reverse_int_array_list(IntArrayList* list);
void sort_int_array_list(IntArrayList* list);

IntArrayListIterator* create_int_array_list_iterator(IntArrayList* list);
bool has_next(IntArrayListIterator* iterator);
int get_next(IntArrayListIterator* iterator);

#endif //INTARRAYLIST_INT_ARRAY_LIST_H
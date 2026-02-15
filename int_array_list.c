#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>
#include "int_array_list.h"

// Returns a pointer woo
IntArrayList* create_int_array_list(int initial_size) {
    assert(initial_size >= 0);

    IntArrayList *list = malloc(sizeof(IntArrayList));
    list->size = 0;
    list->allocated_size = initial_size;
    list->list = malloc(sizeof(int) * initial_size);

    return list;
}

void add_to_int_array_list(IntArrayList *list, int value) {
    int pos = list->size++;

    if (pos >= list->allocated_size) {
        // bro we don't fit in this thing!!
        // we'll need to increase the allocation size to be allocation_size * 2
        // we can do that by using realloc
        int new_allocated_size = list->allocated_size * 2;
        if (new_allocated_size == 0)
            new_allocated_size = 1;

        list->list = realloc(list->list, sizeof(int) * new_allocated_size);
        list->allocated_size = new_allocated_size;
    }

    list->list[pos] = value;
}

int index_of_int_array_list(IntArrayList *list, int value) {
    // This is quite annoying because we need to find the position of the value on the list
    int i = 0;
    int index = -1;
    while (i != list->size) {
        if (list->list[i] == value) {
            index = i;
            break;
        }
        i++;
    }

    return index;
}

bool remove_from_int_array_list(IntArrayList *list, int value) {
    int index = index_of_int_array_list(list, value);

    // Not found dawg!!
    if (index == -1)
        return false;

    // Okay, so we DID find it
    // To remove it, we'll copy all of the remaining elements down one index
    // This is probably better done with a memcpy/memmove but I'm stupid and I don't know how
    int current_copy_index = index;

    // Claude: This is the most critical issue.
    // Your copy loop goes while current_copy_index != list->size, which means on the last iteration you're reading list->list[list->size]
    // that's one past the valid data, an out-of-bounds read.
    // while (current_copy_index != list->size) {
    // You could also use
    // memmove(&list->list[index], &list->list[index + 1], sizeof(int) * (list->size - index - 1));
    while (current_copy_index != list->size - 1) {
        list->list[current_copy_index] = list->list[current_copy_index + 1];
        current_copy_index++;
    }

    list->size = list->size - 1;

    return true;
}

void delete_int_array_list(IntArrayList *list) {
    free(list->list);
    free(list);
}

void reverse_int_array_list(IntArrayList *list) {
    int index = 0;

    int* new_list = malloc(list->allocated_size * sizeof(int));

    while (index != list->size) {
        new_list[list->size - index - 1] = list->list[index];
        index++;
    }

    free(list->list);
    list->list = new_list;
}
// Claude says that this is better
// void reverse_int_array_list(IntArrayList *list) {
//     for (int i = 0; i < list->size / 2; i++) {
//         int temp = list->list[i];
//         list->list[i] = list->list[list->size - 1 - i];
//         list->list[list->size - 1 - i] = temp;
//    }
// }
// But idk what tf this is doing so I ain't using it

void sort_int_array_list(IntArrayList *list) {
    // This is insertion sort
    // But damn maybe I'm stupid as hell because I'm struggling to understand it well
    int i = 1;

    // While the list size is larger than i
    while (list->size > i) {
        // We get the current value of the list of i
        int value = list->list[i];
        // We get the previous element's index
        int previous_element_index = i - 1;

        // And while the previous element index is >= 0 (to avoid going into the negative numbers, which would be invalid indices)
        // And the value at the previous element index is LARGER than the current value
        while (previous_element_index >= 0 && list->list[previous_element_index] > value) {
            // We move everything AFTER the previous element index to be +1
            list->list[previous_element_index + 1] = list->list[previous_element_index];
            previous_element_index--;
        }
        // That is, for each element of the list, we'll shift ALL of the elements BEFORE it and figure out if we should move them down or not

        // And now, we set the current value
        list->list[previous_element_index + 1] = value;
        i++;
    }
}

IntArrayListIterator* create_int_array_list_iterator(IntArrayList *list) {
    IntArrayListIterator* iterator = malloc(sizeof(IntArrayListIterator));
    iterator->list = list;
    iterator->current_index = 0;
    return iterator;
}

bool has_next(IntArrayListIterator* iterator) {
    if (iterator->current_index != iterator->list->size)
        return true;

    return false;
}

int get_next(IntArrayListIterator* iterator) {
    return iterator->list->list[iterator->current_index++];
}
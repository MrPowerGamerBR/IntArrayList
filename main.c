#include <stdbool.h>
#include <stdio.h>
#include "int_array_list.h"

int main(void) {
    IntArrayList* list = create_int_array_list(8);

    add_to_int_array_list(list, 4);
    add_to_int_array_list(list, 0);
    add_to_int_array_list(list, 0);
    add_to_int_array_list(list, 2);

    sort_int_array_list(list);

    printf("Size: %d, Allocated: %d\n", list->size, list->allocated_size);

    {
        int i = 0;
        while (i != list->size) {
            printf("Element %d: %d\n", i, list->list[i]);

            i++;
        }
    }

    IntArrayListIterator* iterator = create_int_array_list_iterator(list);

    while (has_next(iterator)) {
        int value = get_next(iterator);
        printf("[Iterator] Element %d: %d\n", iterator->current_index, value);
    }

    bool removed = remove_from_int_array_list(list, 0);

    printf("Removed: %d\n", removed);

    {
        int i = 0;
        while (i != list->size) {
            printf("Element %d: %d\n", i, list->list[i]);

            i++;
        }
    }

    delete_int_array_list(list);

    return 0;
}
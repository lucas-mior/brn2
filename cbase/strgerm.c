// SPDX-License-Identifier: AGPL
// Copyright (c) 2026 Lucas Mior

#if !defined(STRGERM_C)
#define STRGERM_C

#if !defined(TESTING_strgerm)
#if defined(__INCLUDE_LEVEL__) && (__INCLUDE_LEVEL__ == 0)
#define TESTING_strgerm 1
#else
#define TESTING_strgerm 0
#endif
#endif

#include "cbase.h"

_Static_assert(sizeof(StrGerm) == 16 && offsetof(StrGerm, prefix) == 4
               && offsetof(StrGerm, suffix) == 8, "invalid StrGerm layout");

char *
strgerm_data(StrGerm *string) {
    if (string->len <= 12) {
        return (char *)string + offsetof(StrGerm, prefix);
    }
    return string->data;
}

bool
strgerm_equal(StrGerm *left, StrGerm *right) {
    if (left->len != right->len) {
        return false;
    }
    if (memcmp64(left->prefix, right->prefix, 4)) {
        return false;
    }
    if (left->len <= 4) {
        return true;
    }
    return !memcmp64(strgerm_data(left) + 4, strgerm_data(right) + 4,
                     left->len - 4);
}

StrGerm *
strgerm_list_push(StrGermList *list, char *value, int32 len) {
    StrGerm item = {.len = len};

    if (len < 0) {
        error("Error: Invalid StrGerm string length %d.\n", len);
        fatal(EXIT_FAILURE);
    }
    if (len > 12) {
        if (list->arena == NULL) {
            list->arena = arena_create(SIZEMB(2), "strgerm_list");
        }
        item.data = xarena_push(list->arena, (int64)len + 1);
        memcpy64(item.prefix, value, 4);
        memcpy64(item.data, value, len);
        item.data[len] = '\0';
    } else if (len > 0) {
        memcpy64(strgerm_data(&item), value, len);
    }
    ARRAY_PUSH(list->items, item);
    return &list->items[ARRAY_LEN(list->items) - 1];
}

int32
strgerm_list_len(StrGermList *list) {
    return list ? ARRAY_LEN(list->items) : 0;
}

StrGerm *
strgerm_list_at(StrGermList *list, int32 idx) {
    if (idx < 0 || idx >= strgerm_list_len(list)) {
        return NULL;
    }
    return &list->items[idx];
}

void
strgerm_list_clear(StrGermList *list) {
    if (list) {
        ARRAY_CLEAR(list->items);
        arena_reset(list->arena);
    }
    return;
}

void
strgerm_list_destroy(StrGermList *list) {
    if (list) {
        ARRAY_FREE(list->items);
        if (list->arena) {
            arena_destroy(list->arena);
        }
        *list = (StrGermList){0};
    }
    return;
}

#if TESTING_strgerm
#define CBASE_IMPLEMENT
#include "cbase.h"

int
main(void) {
    StrGermList list = {0};
    char value[] = "abcd\0fghijklm";
    for (int32 len = 0; len <= 13; len += 1) {
        strgerm_list_push(&list, value, len);
        strgerm_list_push(&list, value, len);
        StrGerm *a = strgerm_list_at(&list, 2*len);
        StrGerm *b = strgerm_list_at(&list, 2*len + 1);

        ASSERT_EQ(a->len, len);
        ASSERT_EQ(memcmp64(strgerm_data(a), value, len), 0);
        ASSERT(strgerm_equal(a, b));
        ASSERT((list.arena == NULL) == (len <= 12));
    }
    strgerm_list_push(&list, "abcd\0fghijklx", 13);
    ASSERT(!strgerm_equal(list.items + 26, list.items + 28));
    strgerm_list_clear(&list);
    ASSERT_EQ(strgerm_list_len(&list), 0);
    strgerm_list_destroy(&list);
    return 0;
}
#endif

#endif /* STRGERM_C */

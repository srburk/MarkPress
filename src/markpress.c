
#include "markpress.h"

#include <stdlib.h>
#include <stdio.h>

#define STARTING_PAGE_COUNT 8

// Initialize context
void context_init(MarkPressContext_t *context) {
    context->pages = NULL;
    context->count = 0;
    context->capacity = 0;
}

void context_add_page(MarkPressContext_t *context, Page_t page) {
    if (context->count >= context->capacity) {
        int new_cap = context->capacity ? context->capacity * 2 : STARTING_PAGE_COUNT;
        Page_t *new_pages = realloc(context->pages, new_cap * sizeof(Page_t));
        if (!new_pages) {
            fprintf(stderr, "Failed to allocate memory for pages\n");
            exit(1);
        }
        context->pages = new_pages;
        context->capacity = new_cap;
    }
    context->pages[context->count++] = page;
}

// void context_free(MarkPressContext_t *context) {
//     for (size_t i = 0; i < context->count; i++) {
//         fm_free(&context->pages[i].fm); 
//         free(context->pages[i].file.filename); 
//         free(context->pages[i].file.path);
//     }
//     free(context->pages);
//     context->pages = NULL;
//     context->count = 0;
//     context->capacity = 0;
// }
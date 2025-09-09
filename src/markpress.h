
#ifndef MARKPRESS_H_INCLUDED
#define MARKPRESS_H_INCLUDED

#include "frontmatter.h"
#include "filesystem.h"

// a website page
typedef struct {
	File_t file;
	Frontmatter_t fm;
} Page_t;

typedef struct {
	
	Page_t *pages;
	int count;
    int capacity;

} MarkPressContext_t;

void context_init(MarkPressContext_t *context);
void context_add_page(MarkPressContext_t *context, Page_t page);
void context_free(MarkPressContext_t *context);

// static void mp_context_add(MarkPressContext_t *context) {
// 	
// }

// get_tag_pages(MarkPressContext_t *context)

#endif

#ifndef FM_H_INCLUDED
#define FM_H_INCLUDED

#include "filesystem.h"

typedef struct KVNode_t KVNode_t;

typedef struct {
	KVNode_t *head;
	const char **tags;
	int tag_count;
} Frontmatter_t;

void fm_parse_file(Frontmatter_t *fm, File_t *file);

const char *fm_get(Frontmatter_t *fm, const char *key);

void fm_free(Frontmatter_t *fm);

#endif
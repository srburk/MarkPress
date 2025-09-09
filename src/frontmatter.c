
// frontmatter.c

// parse YAML into really basic KV with : and \n as seperators for rows and the KV pairs

#include "frontmatter.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define LINE_BUFFER_SIZE 1024

typedef struct KVNode_t {
	char *key;
	char *value;
	struct KVNode_t *next;
} KVNode_t;

static void fm_put(Frontmatter_t *fm, const char *key, const char *value) {
	KVNode_t *node = malloc(sizeof(KVNode_t));
	node->key = strdup(key);
	node->value = strdup(value);
	if (fm->head) {
		fm->head->next = node;
	} else {
		fm->head = node;
	}
}

void fm_parse_file(Frontmatter_t *fm, File_t *file) {

	if (!file) return;
	if (!file->path) return;
	
	FILE *fp = fopen(file->path, "r");
	
	int barrier_count = 0;
	
	char line_buffer[LINE_BUFFER_SIZE];
	while (fgets(line_buffer, sizeof(line_buffer), fp) && barrier_count < 2) {
		char *p = line_buffer;
		while (*p == ' ' || *p == '\t') p++; // trim leading whitespace
		if (strncmp(p, "---", 3) == 0) {
			barrier_count++;
			continue;
		}
		
		char *colon_seperator = strchr(p, ':');
		if (!colon_seperator) continue; // no match found
		*colon_seperator = '\0'; // manually assign terminator
		char *key = strdup(p);
		
		char *value = colon_seperator + 1;
		while (*value == ' ' || *value == '\t') value++; // trim leading whitespace
		
		fm_put(fm, key, value);
	}
	
	fclose(fp);
}

// implement hashmap eventually
const char *fm_get(Frontmatter_t *fm, const char *key) {
	if (!fm || !key) return NULL;

    KVNode_t *node = fm->head;
    while (node) {
        if (strcmp(node->key, key) == 0) {
            return node->value;
        }
        node = node->next;
    }
    return NULL;
}

void fm_free(Frontmatter_t *fm) {
	if (!fm) return;

    KVNode_t *node = fm->head;
    while (node) {
        KVNode_t *next = node->next;
        free(node->key);
        free(node->value);
        free(node);
        node = next;
    }
    
    fm->head = NULL;
}


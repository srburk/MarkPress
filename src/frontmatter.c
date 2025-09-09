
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

static void put(Frontmatter_t *fm, const char *key, const char *value) {
	KVNode_t *node = malloc(sizeof(KVNode_t));
	node->key = strdup(key);
	node->value = strdup(value);
	node->next = fm->head;
	fm->head = node;
}

static void parse_tags(Frontmatter_t *fm, char *p) {

	char *start_point = p;
	int tag_count = 0;
	while (*p) {
		if (*p == ',') tag_count++;
		p++;
	}
	tag_count++;
	
	fm->tags = malloc(sizeof(char*) * tag_count);
	if (!fm->tags) {
		printf("[ERROR] Coudln't initialize tag array\n");
		return;
	}

	fm->tag_count = 0;	
	p = start_point;

	char *comma_split;
	comma_split = strtok(p, ",");
	while (comma_split) {
		fm->tags[fm->tag_count] = strdup(comma_split);
		fm->tag_count++;
		comma_split = strtok(NULL, ",");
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
		while (*value == ' ' || *value == '\t') value++; // trim leading whitespacefm
		
		// check if key is "tags", in which case we should parse tags
		if (strncmp(key, "tags", 4) == 0) {
			parse_tags(fm, value);
		} else {	
			put(fm, key, value);	
		}
		
		free(key);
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



#include <string.h>
#include "template.h"
#include "markdown.h"

#define KEY_BUFFER_SIZE 128
#define TAG_BUFFER_SIZE 128
#define BLOCK_BUFFER_SIZE 512

// static void process_dynamic_element(const char* tag, MarkPressContext_t *context) {
// 	
// }

void process_template(FILE *in, FILE *out, MarkPressContext_t *context, Page_t page) {

	char c;
    while ((c = fgetc(in)) != EOF) {
        if (c == '@') {
        	
        	// dynamic section
        	char tag[TAG_BUFFER_SIZE];
            int i = 0;
            while ((c = fgetc(in)) != EOF && c != ' ' && i < TAG_BUFFER_SIZE) {
                tag[i++] = c;
            }
            tag[i] = '\0';
            
            size_t tag_len = strlen(tag);
            
            while (c != EOF && c != '[') {
                c = fgetc(in);
            }
            if (c == EOF) break;
            
            char block[BLOCK_BUFFER_SIZE];
            size_t len = 0;
            while ((c = fgetc(in)) != EOF && c != ']' && len < BLOCK_BUFFER_SIZE - 1) {
                block[len++] = c;
            }
            block[len] = '\0';
            
            for (int i = 0; i < context->count; i++) {
            	Page_t page = context->pages[i];
				for (int j = 0; j < page.fm.tag_count; j++) {
					if (strncmp(page.fm.tags[j], tag, tag_len) == 0) {
						
						char *p = block;
                        while (*p) {
                            if (*p == '{') {
                                p++;
                                char key[KEY_BUFFER_SIZE];
                                int ki = 0;
                                while (*p && *p != '}' && ki < KEY_BUFFER_SIZE - 1) {
                                    key[ki++] = *p++;
                                }
                                key[ki] = '\0';
                                if (*p == '}') p++;

                                const char *val = fm_get(&page.fm, key);
								if (val) {
									fputs(val, out);
								} else {
									printf("[ERROR] DYNAMIC could not find key %s in frontmatter\n", key);
								}
                            } else {
                                fputc(*p++, out);
                            }
                        }
					}
				}
            }                    
        } else if (c == '{') {
            char key[KEY_BUFFER_SIZE];
            int i = 0;
            while ((c = fgetc(in)) != EOF && c != '}' && i < KEY_BUFFER_SIZE) {
                key[i++] = c;
            }
            key[i] = '\0';
            
            if (strncmp("content", key, strlen("content")) == 0) {
            	// attempt markdown render
            	render_markdown(page.file, out);
            }

            const char *val = fm_get(&page.fm, key);
            if (val) {
            	fputs(val, out);
            } else {
            	printf("[ERROR] could not find key %s in frontmatter\n", key);
            }
        } else {
            fputc(c, out);
        }
    }
}
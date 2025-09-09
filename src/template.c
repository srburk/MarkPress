
#include "template.h"

#define KEY_BUFFER_SIZE 128

void process_template(FILE *in, FILE *out, Frontmatter_t *fm) {
	char c;
    while ((c = fgetc(in)) != EOF) {
        if (c == '{') {
            char key[KEY_BUFFER_SIZE];
            int i = 0;
            while ((c = fgetc(in)) != EOF && c != '}' && i < KEY_BUFFER_SIZE) {
                key[i++] = c;
            }
            key[i] = '\0';

            const char *val = fm_get(fm, key);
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

#include "markdown.h"
#include "string.h"
#include "stdlib.h"

#define LINE_BUFFER_SIZE 4096

static char *seek_next_char_matching(char **p, const char c) {
	// seek next char matching char 'c' from string pointer location at p. Returns NULL if end of line or can't match
	while (**p != '\0') {
		if (**p == c) {
			return *p;
		}
		(*p)++;
	}
	return NULL;
}

// write link to file and return pointer to end of link
static char *render_link(char *p, FILE *outfile) {
	// first check if valid by checkpointing

	char *start = p;
	
	char *close_bracket;
	if (!(close_bracket = seek_next_char_matching(&p, ']'))) return start;
	p++;
		
	if (*p != '(') return start;
	char *open_link = p;

	char *close_link;
	if (!(close_link = seek_next_char_matching(&p, ')'))) return start;
		
	p = start;
	size_t text_len = close_bracket - p - 1;
    char *text = malloc(text_len + 1);
    memcpy(text, p + 1, text_len);
    text[text_len] = '\0';
    
    size_t url_len = close_link - open_link;
    char *url = malloc(url_len + 1);
    memcpy(url, close_bracket + 2, url_len);
    url[url_len] = '\0';
	
	fprintf(outfile, "<a href=\"%s\">%s</a>", url, text);
	
	free(text);
    free(url);
    
    return close_link;
}

static char *render_bold(char *p, FILE *outfile) {

	char *start = p;
	char *close_asterisk;
	if (!(close_asterisk = seek_next_char_matching(&p, '*'))) return start; // no matches period
	
	// if we are here and never get past, italics
	
	if (!(close_asterisk = seek_next_char_matching(&p, '*'))) return start; // match 2!
	
	fputs("<strong>", outfile);

	p = start;
	size_t text_len = close_asterisk - p;
    char *text = malloc(text_len + 1);
    memcpy(text, p, text_len);
    text[text_len] = '\0';
        
    fputs(text, outfile);
	fputs("</strong>", outfile);
	
	free(text);
	
	return close_asterisk + 2;
	
}

static void render_header(char *p, FILE *outfile) {
	int header_count = 1; // start at 1
	while (*p == '#') { header_count++; p++; };
	char header_open_tag[] = "<h1>";
	header_open_tag[2] = '0' + header_count;
	char header_close_tag[] = "</h1>";
	header_close_tag[3] = '0' + header_count;
	fputs(header_open_tag, outfile);
	fputs(p, outfile);
	fputs(header_close_tag, outfile);
}

// render lines with multiple levels of styling (italics, bold, links)
static void render_line(char *p, FILE *outfile) {

	while (*p == ' ' || *p == '\t') p++; // trim leading whitespace
		
	int asterisk_count;
	while (*p != '\0' && *p != '\n') {
		switch (*p) {
		case '[': // start link comprehension which is if there is a closing ] immediately followed by a closed ()
			p = render_link(p, outfile);
 			break;
 		case '*': // start bold / italics comprehension, 1 is italics, 2 is bold
 			asterisk_count = 0;
 			while (*p == '*') { asterisk_count++; p++; };
 			// act on count
 			if (asterisk_count == 2) {
 				p = render_bold(p, outfile);
 			}
		default:
			fputc(*p, outfile);
			break;
		}
		p++;
	}
}

// STATEs last through lines so header does not count, examples are lists, code blocks, etc.
typedef enum {
	DEFAULT, UNORDERED_LIST, CODE_BLOCK
} MarkdownState_t;

// typedef struct {
// 	MarkdownS
// } MarkdownContext_t;

static void state_transition(MarkdownState_t *state, MarkdownState_t next, FILE *outfile) {
	// state transitions handle different
	
	switch (*state) {
		case CODE_BLOCK:
			if (next == CODE_BLOCK) return;
			fputs("\t</code>\n</pre>\n", outfile);
			break;
		case UNORDERED_LIST:
			if (next == UNORDERED_LIST) return;
			fputs("</ul>\n", outfile);
			break;
		default:
			break;
	}
	// first invocation from defualt
	switch (next) {
		case UNORDERED_LIST:
			fputs("<ul>\n", outfile);
			break;
		case CODE_BLOCK:
			fputs("<pre>\n\t<code>\n", outfile);
			break;
		default:
			break;
	}
	
	*state = next;
}

void render_markdown(File_t file_in, FILE *outfile) {

	if (!outfile) return;
	
	FILE *fp = fopen(file_in.path, "r");
	if (!fp) return;
	
	MarkdownState_t state = DEFAULT;
	int barrier_count = 0;
	
	char line_buffer[LINE_BUFFER_SIZE];
	while (fgets(line_buffer, sizeof(line_buffer), fp)) {
		char *p = line_buffer;

		// skip frontmatter
		if (barrier_count < 2) {
			if (strncmp(p, "---", 3) == 0) {
				barrier_count++;
			}
			continue;
		}
		
		if (*p == '\0' || *p == '\n') continue;
		
		if (state == CODE_BLOCK && *p != '`') { 
			fputs(p, outfile);
			continue; // bypass rendering if in code block
		}
		
		size_t len = strlen(p);
		if (len > 0 && p[len-1] == '\n') p[len-1] = '\0'; // trim newline
		
		// first character check
		switch (*p) {
			case '`':
				// count to 3, this is just the start of a line
				if (*(p + 1) != '`' && *(p + 2) != '`') { render_line(p, outfile); break; };
				
				if (state == CODE_BLOCK) {
					state_transition(&state, DEFAULT, outfile);
				} else {
					state_transition(&state, CODE_BLOCK, outfile);
				}
				break;
			case '#':
				state_transition(&state, DEFAULT, outfile);
				render_header(p, outfile);
				break;
			case '*':
				state_transition(&state, UNORDERED_LIST, outfile);
				
				fputs("<li>", outfile);
				render_line(++p, outfile);
				fputs("</li>", outfile);
				break;
			default:
				if (state == CODE_BLOCK) {
					fputs(p, outfile);
				} else {
					state_transition(&state, DEFAULT, outfile);
					fputs("<p>", outfile);
					render_line(p, outfile);
					fputs("</p>", outfile);
				}
		}
		
		// finish off line
		fputc('\n', outfile);
	}
	
	fclose(fp);
}
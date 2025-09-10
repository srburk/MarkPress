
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
	printf("\nRendering link: %s", p);
	char *start = p;
	
	char *close_bracket;
	if (!(close_bracket = seek_next_char_matching(&p, ']'))) return start;
	p++;
	
	printf("found closing bracket %li char from start\n", close_bracket - start);
	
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
		
	while (*p != '\0' && *p != '\n') {
		switch (*p) {
		case '[': // start link comprehension which is if there is a closing ] immediately followed by a closed ()
			p = render_link(p, outfile);
 			break;
		default:
			fputc(*p, outfile);
			break;
		}
		p++;
	}
}

void render_markdown(File_t file_in, FILE *outfile) {

	if (!outfile) return;
	
	FILE *fp = fopen(file_in.path, "r");
	if (!fp) return;
	
	char line_buffer[LINE_BUFFER_SIZE];
	while (fgets(line_buffer, sizeof(line_buffer), fp)) {
		char *p = line_buffer;
		if (*p == '\0' || *p == '\n') continue;
		while (*p == ' ' || *p == '\t') p++; // trim leading whitespace
		
		size_t len = strlen(p);
		if (len > 0 && p[len-1] == '\n') p[len-1] = '\0'; // trim newline
		
		// first character check
		switch (*p) {
			case '`':
				printf("Code\n");
				break;
			case '#':
				render_header(p, outfile);
				break;
			case '*':
				fputs("<li>", outfile);
				render_line(++p, outfile);
				fputs("</li>", outfile);
				break;
			default:
				fputs("<p>", outfile);
				render_line(p, outfile);
				fputs("</p>", outfile);
		}
		
		// finish off line
		fputc('\n', outfile);
	}
	
	fclose(fp);
}
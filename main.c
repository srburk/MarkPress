
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "src/filesystem.h"
#include "src/frontmatter.h"
#include "src/template.h"
#include "src/markpress.h"

const char *outputPathRelative = "build";

int main(int argc, char *argv[]) {

	if (argc < 2) {
		fprintf(stderr, "Usage: %s <input_path>\n", argv[0]);
		return 1;
	}
	const char *input_path = argv[1];
	
	printf("Opening folder %s\n", input_path);
	Folder_t *folder = fs_open_folder(input_path);
	if (!folder) {
		fprintf(stderr, "Failed to open folder: %s\n", input_path);
		return 1;
	}
	
	MarkPressContext_t context;
	context_init(&context);
	
	File_t *file_ptr;
	while ((file_ptr = fs_next_file(folder))) {
		Frontmatter_t frontmatter;
		frontmatter.head = NULL;
		fm_parse_file(&frontmatter, file_ptr);

		Page_t page;
		page.fm = frontmatter;
		page.file = *file_ptr;
		
		context_add_page(&context, page);
	}
			
	fs_close_folder(folder);
	
	// 	Page render pass
	for (int i = 0; i < context.count; i++) {
	
		Page_t page = context.pages[i];
		
		FILE *template = fopen("./test/templates/posts_template.html", "r");
		
		size_t output_path_len = strlen(outputPathRelative) + 1 /*slash*/ 
						 + strlen(page.file.filename) 
						 + strlen(".html") 
						 + 1 /*null*/;		
		char *outputPath = malloc(output_path_len);
		snprintf(outputPath, output_path_len, "%s/%s.html", outputPathRelative, page.file.filename);
		FILE *output = fopen(outputPath, "wb");
		if (!output) printf("Failed to open output file: %s", outputPath);
		free(outputPath);
	
		process_template(template, output, &context, page);
		
		fclose(template);
		fclose(output);	
	}
// 			
// 	fs_close_file(file_ptr);
	// remember to clean Pages and fm_free 

	return 0;
}
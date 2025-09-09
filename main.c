
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "src/filesystem.h"
#include "src/frontmatter.h"
#include "src/template.h"
#include "src/markpress.h"

const char *outputPathRelative = "build";

int main() {
	
// 	Main mode of operation, point at a folder and say go

	MarkPressContext_t context;
	context_init(&context);

	Folder_t *folder = fs_open_folder("test/posts");
	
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
		FILE *output = fopen(outputPath, "w");
		if (!output) printf("Failed to open output file: %s", outputPath);
		free(outputPath);
	
		process_template(template, output, &context, &page.fm);
		
		fclose(template);
		fclose(output);	
	}
// 			
// 	fs_close_file(file_ptr);
	// remember to clean Pages and fm_free 

	return 0;
}
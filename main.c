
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

	Folder_t *folder = fs_open_folder("test/posts");
	
	File_t *file_ptr;
	while ((file_ptr = fs_next_file(folder))) {
		printf("File: %s at %s\n", file_ptr->filename, file_ptr->path);
		Frontmatter_t frontmatter;
		frontmatter.head = NULL;
		fm_parse_file(&frontmatter, file_ptr);

		Page_t page;
		page.fm = frontmatter;
		
		for (int i = 0; i < frontmatter.tag_count; i++) {
			printf("%s\n", frontmatter.tags[i]);
		}
		
		FILE *template = fopen("./test/templates/posts_template.html", "r");
		
		size_t output_path_len = strlen(outputPathRelative) + 1 /*slash*/ 
                         + strlen(file_ptr->filename) 
                         + strlen(".html") 
                         + 1 /*null*/;		
		char *outputPath = malloc(output_path_len);
		snprintf(outputPath, output_path_len, "%s/%s.html", outputPathRelative, file_ptr->filename);
		FILE *output = fopen(outputPath, "w");
		if (!output) printf("Failed to open output file: %s", outputPath);
		free(outputPath);

		process_template(template, output, &frontmatter);
		
		fclose(template);
		fclose(output);
				
		fs_close_file(file_ptr);
	}
	
	fs_close_folder(folder);
	// remember to clean Pages and fm_free 

	return 0;
}
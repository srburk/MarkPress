
#include <stdio.h>

#include "src/filesystem.h"
#include "src/frontmatter.h"

const char *outputPathRelative = "/build";

int main() {
	
// 	Main mode of operation, point at a folder and say go

	Folder_t *folder = fs_open_folder("test/posts");
	
	File_t *file;
	while ((file = fs_next_file(folder))) {
		printf("File: %s at %s\n", file->filename, file->path);
		Frontmatter_t frontmatter;
		frontmatter.head = NULL;
		fm_parse_file(&frontmatter, file);
		
		const char* title;
		if ((title = fm_get(&frontmatter, "title"))) {
			printf("Title: %s\n", title);
		}		
		
		fs_close_file(file);
	}
	
	fs_close_folder(folder);

	return 0;
}
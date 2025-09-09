
#include "filesystem.h"

#include <dirent.h> // POSIX
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// portable folder struct
struct Folder_t {
	DIR *dir;
	char *path;
};

Folder_t *fs_open_folder(const char *folderpath) {
	Folder_t *folder = malloc(sizeof(Folder_t));
	if (!folder) return NULL;
	
	folder->dir = opendir(folderpath);
	if (!folder->dir) {
		free(folder);
		return NULL;
	}
	folder->path = strdup(folderpath);
	
	return folder;
}

File_t *fs_next_file(Folder_t *folder) {
	if (!folder) return NULL;
	
	struct dirent *ent;
	
	while ((ent = readdir(folder->dir))) {
   		if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
        	continue;
        
        File_t *file = malloc(sizeof(File_t));
		if (!file) return NULL;
		
		file->filename = strdup(ent->d_name);
		
		size_t fullpath_len = strlen(folder->path) + strlen(ent->d_name) + 2;
		file->path = malloc(fullpath_len);
		snprintf(file->path, fullpath_len, "%s/%s", folder->path, ent->d_name);
		
		return file;
	}
	
	return NULL;
}

void fs_close_file(File_t *file) {
	if (!file) return;
	if (file->filename) free(file->filename);
	if (file->path) free(file->path);
	free(file);
}

void fs_close_folder(Folder_t *folder) {
	if (!folder) return;
	if (folder->dir) closedir(folder->dir);
	if (folder->path) free(folder->path);
	free(folder);
}
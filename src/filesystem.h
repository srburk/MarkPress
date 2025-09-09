
#ifndef FS_H_INCLUDED
#define FS_H_INCLUDED

typedef struct {
	char *filename;
	char *path;
} File_t;

typedef struct Folder_t Folder_t;

Folder_t *fs_open_folder(const char *folderpath);
File_t *fs_next_file(Folder_t *folder);

void fs_close_file(File_t *file);
void fs_close_folder(Folder_t *folder);

#endif
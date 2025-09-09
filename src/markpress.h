
#ifndef MARKPRESS_H_INCLUDED
#define MARKPRESS_H_INCLUDED

#include "frontmatter.h"
#include "filesystem.h"

// a website page
typedef struct {
	File_t file;
	Frontmatter_t fm;
} Page_t;

typedef struct {
	
// 	Page_t 

} MarkPressContext_t;

// static void mp_context_add(MarkPressContext_t *context) {
// 	
// }

#endif
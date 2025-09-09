
#ifndef TEMPLATE_H_INCLUDED
#define TEMPLATE_H_INCLUDED

#include "frontmatter.h"
#include "markpress.h"
#include <stdio.h>

void process_template(FILE *in, FILE *out, MarkPressContext_t *context, Frontmatter_t *fm);

#endif
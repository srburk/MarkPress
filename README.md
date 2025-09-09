
# MarkPress

Static site generator. An exercise in system design for portability and extensibility.

## Why C?

C is fun! C is powerful, C is flexible, C will work forever.

## Design Methodology

**Primitive:** Every page is a file, everything is a tag

Dynamic injection into templates based on markdown. The program is a mapper that takes in markdown / txt files and puts them inside html templates.

Files might define:
- name
- date
- draft status
- template path (this could maybe also be configured with .config file)
- *any custom field* that the program tries to match with field names in the template

**Problems to solve:**

1. Iteration - Say you want to render a preview of the 5 most recent articles. How can you define this behavior from a template?
2. Minimal dependencies - Own your stack
3. Hot reload minimal server for dev and smart rebuilding based on dependency changes instead of everything

## Features

Dynamic plugin system (load hunspell / grammar libs for preprocessing checks)
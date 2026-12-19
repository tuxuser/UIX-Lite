// The files of a disc image: one .iso or .cci, or a split image named
// name.1.iso, name.2.iso, ... or name.part 00.iso, name.part 01.iso, ...
// (likewise .cci). Freestanding, so the host tests build it too.

#ifndef IMAGE_PARTS_H
#define IMAGE_PARTS_H

#define MAX_IMAGE_PARTS 8
#define MAX_IMAGE_PATH  260

typedef int (*FILE_EXISTS)(const char* path);

// Writes the image's part paths to buf, each NUL-terminated, one after
// another, and returns how many. Any part of a split image gives all of
// them, from part 1 up to the first missing one. Returns 0 when the parts
// found stop before the one given, or the paths do not fit in size bytes.
// Paths are shorter than MAX_IMAGE_PATH.
int find_image_parts(const char* path, char* buf, int size, FILE_EXISTS exists);

// Whether a file name (no folder) starts a disc image: name.iso, name.1.iso
// or name.part 00.iso, likewise .cci, in any case.
int is_first_image_part(const char* name);

// Whether name is a first part that comes before best (empty for none),
// ignoring case. Picks the same image each time a folder holds several.
int is_better_image(const char* name, const char* best);

#endif

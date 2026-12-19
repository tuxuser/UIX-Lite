#include "image_parts.h"

// Where the part number of "name.N.ext" (N 1-9) or "name.part NN.ext"
// (NN from 00) sits in a path, and which part it names, counted from 0.
typedef struct
{
	int At;
	int Width;
	int Index;
} PART_NUMBER;

static char lower(char c)
{
	return c >= 'A' && c <= 'Z' ? (char)(c - 'A' + 'a') : c;
}

static int is_digit(char c)
{
	return c >= '0' && c <= '9';
}

static int same_text(const char* s, const char* lowerText)
{
	for (; *lowerText; s++, lowerText++)
		if (lower(*s) != *lowerText)
			return 0;
	return 1;
}

static int copy_string(char* to, const char* from)
{
	int n = 0;
	for (; from[n]; n++)
		to[n] = from[n];
	to[n] = 0;
	return n;
}

static int length_of(const char* s)
{
	int n = 0;
	while (s[n])
		n++;
	return n;
}

// The extension's dot, or -1 when the file name has none.
static int find_extension(const char* path, int length)
{
	int dot = length;
	while (dot > 0 && path[dot - 1] != '.' && path[dot - 1] != '\\')
		dot--;
	return dot > 0 && path[dot - 1] == '.' ? dot - 1 : -1;
}

static int find_part_number(const char* path, int dot, PART_NUMBER* part)
{
	if (dot >= 2 && path[dot - 2] == '.' && path[dot - 1] >= '1' && path[dot - 1] <= '9')
	{
		part->At = dot - 1;
		part->Width = 1;
		part->Index = path[dot - 1] - '1';
		return 1;
	}
	if (dot >= 8 && same_text(path + dot - 8, ".part ") && is_digit(path[dot - 2]) && is_digit(path[dot - 1]))
	{
		part->At = dot - 2;
		part->Width = 2;
		part->Index = (path[dot - 2] - '0') * 10 + path[dot - 1] - '0';
		return 1;
	}
	return 0;
}

static void write_part_number(char* path, const PART_NUMBER* part, int index)
{
	if (part->Width == 1)
		path[part->At] = (char)('1' + index);
	else
	{
		path[part->At] = (char)('0' + index / 10);
		path[part->At + 1] = (char)('0' + index % 10);
	}
}

int find_image_parts(const char* path, char* buf, int size, FILE_EXISTS exists)
{
	char probe[MAX_IMAGE_PATH];
	int length = length_of(path);
	if (length >= MAX_IMAGE_PATH || length + 1 > size)
		return 0;
	PART_NUMBER part;
	int dot = find_extension(path, length);
	if (dot < 0 || !find_part_number(path, dot, &part))
	{
		copy_string(buf, path);
		return 1;
	}
	copy_string(probe, path);
	int count = 0, used = 0;
	for (; count < MAX_IMAGE_PARTS; count++)
	{
		write_part_number(probe, &part, count);
		if (!exists(probe))
			break;
		if (used + length + 1 > size)
			return 0;
		used += copy_string(buf + used, probe) + 1;
	}
	// The chosen part must be among them, or the image would boot cut short.
	return part.Index < count ? count : 0;
}

int is_first_image_part(const char* name)
{
	int length = length_of(name);
	int dot = find_extension(name, length);
	if (dot < 1 || length - dot != 4 || !(same_text(name + dot, ".iso") || same_text(name + dot, ".cci")))
		return 0;
	PART_NUMBER part;
	return !find_part_number(name, dot, &part) || part.Index == 0;
}

int is_better_image(const char* name, const char* best)
{
	if (!is_first_image_part(name))
		return 0;
	if (!best[0])
		return 1;
	for (; *name && lower(*name) == lower(*best); name++, best++)
		;
	return (unsigned char)lower(*name) < (unsigned char)lower(*best);
}

#include "image_parts.h"

static int copy_string(char* to, const char* from)
{
	int n = 0;
	for (; from[n]; n++)
		to[n] = from[n];
	to[n] = 0;
	return n;
}

// Finds the part digit N of "name.N.ext"; false when the file name has none.
static int find_part_digit(const char* path, int length, int* digit)
{
	int dot = length;
	while (dot > 0 && path[dot - 1] != '.' && path[dot - 1] != '\\')
		dot--;
	dot--; // the extension's dot
	if (dot < 2 || path[dot] != '.' || path[dot - 2] != '.' || path[dot - 1] < '1' || path[dot - 1] > '9')
		return 0;
	*digit = dot - 1;
	return 1;
}

int find_image_parts(const char* path, char* buf, int size, FILE_EXISTS exists)
{
	char probe[MAX_IMAGE_PATH];
	int length = 0;
	while (path[length])
		length++;
	if (length >= MAX_IMAGE_PATH || length + 1 > size)
		return 0;
	int digit;
	if (!find_part_digit(path, length, &digit))
	{
		copy_string(buf, path);
		return 1;
	}
	copy_string(probe, path);
	int count = 0, used = 0;
	for (; count < MAX_IMAGE_PARTS; count++)
	{
		probe[digit] = (char)('1' + count);
		if (!exists(probe))
			break;
		if (used + length + 1 > size)
			return 0;
		used += copy_string(buf + used, probe) + 1;
	}
	// The chosen part must be among them, or the image would boot cut short.
	return path[digit] - '0' <= count ? count : 0;
}

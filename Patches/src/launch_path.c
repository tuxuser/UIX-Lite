// launch_path.c: see launch_path.h.

#include "launch_path.h"

static const struct
{
	char        letter;
	const char* device;
} kDevices[] = {
	{ 'C', "\\Device\\Harddisk0\\Partition1" },
	{ 'Y', "\\Device\\Harddisk0\\Partition2" },
	{ 'B', "\\Device\\CdRom0" },
	{ 'S', "\\Device\\Harddisk0\\Partition3" },
	{ 'V', "\\Device\\Harddisk0\\Partition4" },
	{ 'W', "\\Device\\Harddisk0\\Partition5" },
	{ 'N', "\\Device\\Harddisk0\\Partition6" },
	{ 'O', "\\Device\\Harddisk0\\Partition7" },
	{ 'P', "\\Device\\Harddisk1\\Partition6" },
	{ 'Q', "\\Device\\Harddisk1\\Partition7" },
	{ 'R', "\\Device\\Harddisk1\\Partition1" },
};

int launch_path(const char* real, char* out, int cap)
{
	if (!real[0] || real[1] != ':' || real[2] != '\\' || !real[3])
		return 0;
	const char* device = 0;
	for (unsigned i = 0; i < sizeof(kDevices) / sizeof(kDevices[0]); i++)
		if (kDevices[i].letter == real[0])
			device = kDevices[i].device;
	if (!device)
		return 0;

	int n = 0;
	for (const char* d = device; *d; d++)
	{
		if (n >= cap - 1)
			return 0;
		out[n++] = *d;
	}
	// "\dir\file" after the device; the last backslash becomes ';'
	int last = n;
	for (const char* p = real + 2; *p; p++)
	{
		if (n >= cap - 1)
			return 0;
		if (*p == '\\')
			last = n;
		out[n++] = *p;
	}
	if (out[n - 1] == '\\')
		return 0;
	out[last] = ';';
	out[n] = 0;
	return 1;
}

// Host test of launch_path.c. Run with ./test.sh.

#include "../src/launch_path.h"

#include <stdio.h>
#include <string.h>

static int g_failures;

// Expects real to give want, or no path when want is NULL.
static void expect(const char* real, int cap, const char* want)
{
	char out[600];
	memset(out, 'x', sizeof(out));
	int ok = launch_path(real, out, cap);
	if (want ? ok && strcmp(out, want) == 0 : !ok)
		return;
	g_failures++;
	printf("FAIL %s: %s\n", real, ok ? out : "(none)");
}

int main(void)
{
	expect("C:\\Apps\\ClassicXboxStore\\default.xbe", 600,
	       "\\Device\\Harddisk0\\Partition1\\Apps\\ClassicXboxStore;default.xbe");
	expect("Y:\\xboxdash.xbe", 600, "\\Device\\Harddisk0\\Partition2;xboxdash.xbe");
	expect("N:\\Games\\Halo\\default.xbe", 600, "\\Device\\Harddisk0\\Partition6\\Games\\Halo;default.xbe");
	expect("O:\\a.xbe", 600, "\\Device\\Harddisk0\\Partition7;a.xbe");
	expect("R:\\a.xbe", 600, "\\Device\\Harddisk1\\Partition1;a.xbe");
	expect("P:\\a.xbe", 600, "\\Device\\Harddisk1\\Partition6;a.xbe");
	expect("Q:\\a.xbe", 600, "\\Device\\Harddisk1\\Partition7;a.xbe");
	expect("B:\\default.xbe", 600, "\\Device\\CdRom0;default.xbe");
	expect("S:\\a.xbe", 600, "\\Device\\Harddisk0\\Partition3;a.xbe");
	expect("V:\\a.xbe", 600, "\\Device\\Harddisk0\\Partition4;a.xbe");
	expect("W:\\a.xbe", 600, "\\Device\\Harddisk0\\Partition5;a.xbe");
	expect("D:\\a.xbe", 600, NULL);       // the dashboard's D: is not in the FTP tree
	expect("Z:\\a.xbe", 600, NULL);       // not a drive the FTP tree has
	expect("C:\\", 600, NULL);            // no file name
	expect("C:\\Apps\\", 600, NULL);       // a folder
	expect("C:", 600, NULL);
	expect("", 600, NULL);
	expect("C:\\Apps\\a.xbe", 40, "\\Device\\Harddisk0\\Partition1\\Apps;a.xbe"); // exactly fits
	expect("C:\\Apps\\a.xbe", 39, NULL);  // one byte short
	if (g_failures)
		return 1;
	printf("launch_path: ok\n");
	return 0;
}

// Host test of image_parts.c. Run with ./test.sh.

#include "../src/image_parts.h"

#include <stdio.h>
#include <string.h>

static const char* const* g_files;

static int fake_exists(const char* path)
{
	for (const char* const* f = g_files; *f; f++)
		if (strcmp(*f, path) == 0)
			return 1;
	return 0;
}

static int g_failures;

// Expects the parts found for path to be want (NULL-terminated).
static void expect_parts(const char* path, const char* const* files, const char* const* want)
{
	char buf[1024];
	g_files = files;
	int n = find_image_parts(path, buf, sizeof(buf), fake_exists);
	int wantCount = 0;
	while (want[wantCount])
		wantCount++;
	int ok = n == wantCount;
	const char* p = buf;
	for (int i = 0; ok && i < n; p += strlen(p) + 1, i++)
		ok = strcmp(p, want[i]) == 0;
	if (!ok)
	{
		g_failures++;
		printf("FAIL %s: %d part(s):", path, n);
		p = buf;
		for (int i = 0; i < n; p += strlen(p) + 1, i++)
			printf(" %s", p);
		printf("\n");
	}
}

static void expect_first(const char* name, int want)
{
	if (is_first_image_part(name) == want)
		return;
	g_failures++;
	printf("FAIL %s: first part %d\n", name, !want);
}

static void expect_better(const char* name, const char* best, int want)
{
	if (is_better_image(name, best) == want)
		return;
	g_failures++;
	printf("FAIL %s over \"%s\": %d\n", name, best, !want);
}

#define LIST(...) ((const char* const[]){ __VA_ARGS__, 0 })
#define NONE      ((const char* const[]){ 0 })

int main(void)
{
	const char* dir = "\\Device\\Harddisk0\\Partition6\\Games\\Halo\\";
	char one[128], two[128], three[128], plain[128], cci1[128], cci2[128];
	snprintf(one, sizeof(one), "%sdefault.1.iso", dir);
	snprintf(two, sizeof(two), "%sdefault.2.iso", dir);
	snprintf(three, sizeof(three), "%sdefault.3.iso", dir);
	snprintf(plain, sizeof(plain), "%sdefault.iso", dir);
	snprintf(cci1, sizeof(cci1), "%sdefault.1.CCI", dir);
	snprintf(cci2, sizeof(cci2), "%sdefault.2.CCI", dir);

	expect_parts(plain, LIST(plain), LIST(plain));
	expect_parts(one, LIST(one, two), LIST(one, two));
	expect_parts(two, LIST(one, two), LIST(one, two));
	expect_parts(one, LIST(one, two, three), LIST(one, two, three));
	expect_parts(one, LIST(one, three), LIST(one));
	expect_parts(two, LIST(two), NONE);
	expect_parts(cci1, LIST(cci1, cci2), LIST(cci1, cci2));
	expect_parts(three, LIST(one, three), NONE);

	char nine[9][128];
	for (int i = 0; i < 9; i++)
		snprintf(nine[i], sizeof(nine[i]), "%sdefault.%d.iso", dir, i + 1);
	const char* const all[] = { nine[0], nine[1], nine[2], nine[3], nine[4], nine[5], nine[6], nine[7], nine[8], 0 };
	expect_parts(nine[8], all, NONE);

	char p00[128], p01[128], p02[128], P00[128], P01[128];
	snprintf(p00, sizeof(p00), "%sHalo.part 00.iso", dir);
	snprintf(p01, sizeof(p01), "%sHalo.part 01.iso", dir);
	snprintf(p02, sizeof(p02), "%sHalo.part 02.iso", dir);
	snprintf(P00, sizeof(P00), "%sHALO.PART 00.CCI", dir);
	snprintf(P01, sizeof(P01), "%sHALO.PART 01.CCI", dir);
	expect_parts(p00, LIST(p00), LIST(p00));
	expect_parts(p00, LIST(p00, p01), LIST(p00, p01));
	expect_parts(p01, LIST(p00, p01, p02), LIST(p00, p01, p02));
	expect_parts(p01, LIST(p01), NONE);
	expect_parts(p02, LIST(p00, p02), NONE);
	expect_parts(P01, LIST(P00, P01), LIST(P00, P01));

	expect_first("default.iso", 1);
	expect_first("Some Name.CCI", 1);
	expect_first("Some Name.1.iso", 1);
	expect_first("Some Name.part 00.iso", 1);
	expect_first("Some Name.PART 00.cci", 1);
	expect_first("Some Name.2.iso", 0);
	expect_first("Some Name.part 01.iso", 0);
	expect_first("Some Name.txt", 0);
	expect_first("iso", 0);
	expect_first("Some Name.isox", 0);
	expect_first("Some Name part 01.iso", 1);
	expect_first("Some Name.part 1.iso", 1);
	expect_first("Some Name.0.iso", 1);
	expect_first("Some Name.12.iso", 1);
	expect_better("a.part 00.iso", "a.1.iso", 0);
	expect_better("a.1.iso", "a.part 00.iso", 1);

	expect_better("b.iso", "", 1);
	expect_better("a.iso", "b.iso", 1);
	expect_better("A.iso", "b.iso", 1);
	expect_better("B.iso", "a.iso", 0);
	expect_better("Disc 2.iso", "Disc 1.iso", 0);
	expect_better("a.2.iso", "", 0);
	expect_better("a.txt", "", 0);

	char buf[128];
	g_files = LIST(one, two);
	if (find_image_parts(one, buf, (int)strlen(one) + 1, fake_exists) != 0)
	{
		g_failures++;
		printf("FAIL parts longer than the buffer are not refused\n");
	}

	if (g_failures)
		return 1;
	printf("image_parts: ok\n");
	return 0;
}

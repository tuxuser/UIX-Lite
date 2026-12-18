// launch.c: see launch.h. The same launch page nxdk's XLaunchXBEEx writes.

#include "dash5960.h"
#include "launch.h"

#define LAUNCH_PAGE_SIZE      0x1000
#define LDT_TITLE             0
#define DASHBOARD_TITLE_ID    0xFFFE0000
#define HalRebootRoutine      1
#define HalQuickRebootRoutine 2

_Static_assert(sizeof(LAUNCH_DATA_PAGE) == LAUNCH_PAGE_SIZE, "the launch page is one page");

int prepare_launch(const char* launchPath)
{
	if (!LaunchDataPage)
		LaunchDataPage = (LAUNCH_DATA_PAGE*)MmAllocateContiguousMemory(LAUNCH_PAGE_SIZE);
	LAUNCH_DATA_PAGE* page = LaunchDataPage;
	if (!page)
		return 0;
	MmPersistContiguousMemory(page, LAUNCH_PAGE_SIZE, 1);
	for (int i = 0; i < LAUNCH_PAGE_SIZE; i++)
		((BYTE*)page)[i] = 0;
	page->dwLaunchDataType = LDT_TITLE;
	page->dwTitleId = DASHBOARD_TITLE_ID;
	for (int i = 0; launchPath[i] && i < (int)sizeof(page->szLaunchPath) - 1; i++)
		page->szLaunchPath[i] = launchPath[i];
	return 1;
}

void launch_prepared(void)
{
	HalReturnToFirmware(HalQuickRebootRoutine);
}

void reboot_console(void)
{
	HalReturnToFirmware(HalRebootRoutine);
}

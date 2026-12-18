// launch.h: leave the dashboard for an XBE, or restart the console.

#pragma once

// Writes the launch page for the XBE at a kernel launch path (launch_path.h).
// 0 when the page cannot be allocated.
int prepare_launch(const char* launchPath);

// Starts the prepared XBE with a quick reboot.
void launch_prepared(void);

// A full restart, through the BIOS.
void reboot_console(void);

// The kernel's launch path of an XBE. Freestanding, so the host tests build it too.

#ifndef LAUNCH_PATH_H
#define LAUNCH_PATH_H

// "C:\Apps\Store\default.xbe" (the dashboard's upper-case drive letters, as
// the FTP server maps them) to "\Device\Harddisk0\Partition1\Apps\Store;default.xbe",
// NUL-terminated in out. Returns 0 for an unknown drive, a path without a file
// name, or one that does not fit in cap bytes.
int launch_path(const char* real, char* out, int cap);

#endif

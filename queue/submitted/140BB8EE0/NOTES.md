Import slot 0x1415DC748 named GlobalMemoryStatusEx. Evidence: every caller (0x14015304F, 0x1407F3E14, 0x140BD7217,
this one) passes the address of a stack struct whose first dword is set to 0x40 just before the call
(sizeof(MEMORYSTATUSEX) on x64), then reads dwords at +4 (dwMemoryLoad, formatted at 0x140BD721D) and qwords from +8
(ullTotalPhys and the rest); 0x14015304F tests the BOOL result.

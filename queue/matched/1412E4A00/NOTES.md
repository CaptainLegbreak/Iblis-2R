Import slot 0x14154E870 named QueryPerformanceCounter. Evidence: callers such as 0x140039410, 0x140053530 and 0x14007F7E0
call it with a stack LARGE_INTEGER, then divide by a cached frequency (0x141C2D860) and scale by 1,000,000,000. That is
std::chrono::steady_clock::now() in MSVC's STL.

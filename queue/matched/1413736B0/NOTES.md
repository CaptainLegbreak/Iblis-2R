Import slot 0x1415DC8A8 named QueryPerformanceCounter. Evidence: callers such as 0x1400394C0, 0x140053610 and 0x14007F7E0
call it with a stack LARGE_INTEGER, then divide by a cached frequency (0x141D1CA38) and scale by 1,000,000,000. That is
std::chrono::steady_clock::now() in MSVC's STL.

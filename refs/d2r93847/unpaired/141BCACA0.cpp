// The current time in 100 ns ticks (the runtime's _Xtime_get_ticks, as std::chrono::system_clock::now() reads it),
// scaled by 100.

extern "C" long long __cdecl _Xtime_get_ticks();

// 0x0000000141BCACA0
long long sub_0000000141BCACA0()
{
    return _Xtime_get_ticks() * 100;
}

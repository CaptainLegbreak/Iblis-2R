// Ported from D2R 93847 0x0000000141315930 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// The system time in milliseconds (timeGetTime) scaled by 1000 (microseconds).

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// 0x000000014153F3A0
unsigned long long sub_000000014153F3A0()
{
    return static_cast<unsigned long long>(timeGetTime()) * 1000;
}

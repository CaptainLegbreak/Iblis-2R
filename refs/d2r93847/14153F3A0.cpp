// The system time in milliseconds (timeGetTime) scaled by 1000 (microseconds).

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// 0x0000000141315930
unsigned long long sub_0000000141315930()
{
    return static_cast<unsigned long long>(timeGetTime()) * 1000;
}

extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableSRW(void*, void*, unsigned long, unsigned long);
extern "C" [[noreturn]] void __cdecl terminate(); // 0x0000000141504DC8
// 0x00000001415175F4
void sub_00000001415175F4(void* cond, void* lock)
{
    if (SleepConditionVariableSRW(reinterpret_cast<char*>(cond) + 8, reinterpret_cast<char*>(lock) + 8, 0xFFFFFFFF, 0) == 0)
        terminate();
}

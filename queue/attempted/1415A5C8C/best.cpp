extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableCS(void*, void*, unsigned long);
extern "C" [[noreturn]] void __cdecl terminate(); // 0x0000000141593488
// 0x00000001415A5C8C
void sub_00000001415A5C8C(void* cond, void* cs)
{
    if (SleepConditionVariableCS(reinterpret_cast<char*>(cond) + 8, reinterpret_cast<char*>(cs) + 8, 0xFFFFFFFF) == 0)
        terminate();
}

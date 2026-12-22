extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableCS(void*, void*, unsigned long);
// 0x00000001415A5CDC
bool sub_00000001415A5CDC(void* cond, void* cs, unsigned long timeout)
{
    return SleepConditionVariableCS(reinterpret_cast<char*>(cond) + 8, reinterpret_cast<char*>(cs) + 8, timeout) != 0;
}

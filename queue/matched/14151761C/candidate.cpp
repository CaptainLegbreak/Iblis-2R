extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableCS(void*, void*, unsigned long);
// 0x000000014151761C
bool sub_000000014151761C(void* cond, void* cs, unsigned long timeout)
{
    return SleepConditionVariableCS(reinterpret_cast<char*>(cond) + 8, reinterpret_cast<char*>(cs) + 8, timeout) != 0;
}

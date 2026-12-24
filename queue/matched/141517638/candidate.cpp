extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableSRW(void*, void*, unsigned long, unsigned long);
// 0x0000000141517638
bool sub_0000000141517638(void* cond, void* lock, unsigned long timeout)
{
    return SleepConditionVariableSRW(reinterpret_cast<char*>(cond) + 8, reinterpret_cast<char*>(lock) + 8, timeout, 0) != 0;
}

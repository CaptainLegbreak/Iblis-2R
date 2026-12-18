// Initializes the condition variable at the start of the object and reports success.

extern "C" __declspec(dllimport) void __stdcall InitializeConditionVariable(void* pConditionVariable);

// 0x000000014122C980
bool sub_000000014122C980(void* pConditionVariable)
{
    InitializeConditionVariable(pConditionVariable);
    return true;
}

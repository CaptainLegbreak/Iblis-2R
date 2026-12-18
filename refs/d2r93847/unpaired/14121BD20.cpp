// Debug check: when the condition fails, breaks into the debugger if 0x14121B880 asks for it.

extern "C" void __debugbreak();
bool sub_000000014121B880(bool* pCondition);   // 0x000000014121B880

// 0x000000014121BD20
void sub_000000014121BD20(bool bCondition)
{
    if (!bCondition)
    {
        bool bValue = bCondition;
        if (sub_000000014121B880(&bValue))
        {
            __debugbreak();
        }
    }
}

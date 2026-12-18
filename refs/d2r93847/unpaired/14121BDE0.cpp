// Debug check: when the condition fails, breaks into the debugger if 0x14121B910 asks for it.

extern "C" void __debugbreak();
bool sub_000000014121B910(bool* pCondition);   // 0x000000014121B910

// 0x000000014121BDE0
void sub_000000014121BDE0(bool bCondition)
{
    if (!bCondition)
    {
        bool bValue = bCondition;
        if (sub_000000014121B910(&bValue))
        {
            __debugbreak();
        }
    }
}

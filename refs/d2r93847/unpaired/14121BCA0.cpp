// Debug check: when the condition fails, breaks into the debugger if 0x14121B8B0 asks for it.

extern "C" void __debugbreak();
bool sub_000000014121B8B0(bool* pCondition);   // 0x000000014121B8B0

// 0x000000014121BCA0
void sub_000000014121BCA0(bool bCondition)
{
    if (!bCondition)
    {
        bool bValue = bCondition;
        if (sub_000000014121B8B0(&bValue))
        {
            __debugbreak();
        }
    }
}

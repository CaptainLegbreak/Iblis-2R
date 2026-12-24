extern char g_0000000141C44150[];   // 0x0000000141C44150
void sub_0000000140AEB4F0(void* pTarget);   // 0x0000000140AEB4F0

struct Entry_0000000140AEB7D0
{
    void* pValue;
    int nCount;
    Entry_0000000140AEB7D0(void* p) : pValue(p), nCount(0) {}
};

// Records the first argument's value once, then runs the shared handler on this entry's slot.
// 0x0000000140AEB7D0
void sub_0000000140AEB7D0(void** pFirst, ...)
{
    static Entry_0000000140AEB7D0 s_tEntry(*pFirst);
    sub_0000000140AEB4F0(g_0000000141C44150);
}

extern char g_0000000141D33310[];   // 0x0000000141D33310
void sub_0000000140B65450(void* pTarget);   // 0x0000000140B65450

struct Entry_0000000140B65740
{
    void* pValue;
    int nCount;
    Entry_0000000140B65740(void* p) : pValue(p), nCount(0) {}
};

// Records the first argument's value once, then runs the shared handler on this entry's slot.
// 0x0000000140B65740
void sub_0000000140B65740(void** pFirst, ...)
{
    static Entry_0000000140B65740 s_tEntry(*pFirst);
    sub_0000000140B65450(g_0000000141D33310);
}

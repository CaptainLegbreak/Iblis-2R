inline void* operator new[](unsigned long long nSize, void* pWhere) { return pWhere; }

struct sub_000000014002F5E0_Element
{
    sub_000000014002F5E0_Element();   // 0x0000000140105EC0

    void* pFirst; void* pSecond;
};

extern sub_000000014002F5E0_Element g_0000000141E12220[8];   // 0x0000000141E12220

// Stands for the compiler's dynamic initializer (??__E) of the static array at 0x141E12220.
// 0x000000014002F5E0
void sub_000000014002F5E0()
{
    new (g_0000000141E12220) sub_000000014002F5E0_Element[8];
}

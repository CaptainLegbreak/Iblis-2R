inline void* operator new[](unsigned long long nSize, void* pWhere) { return pWhere; }

struct sub_000000014002CEB0_Element
{
    sub_000000014002CEB0_Element();   // 0x00000001400789D0

    char aData[0x3F];
};

extern sub_000000014002CEB0_Element g_0000000141E11470[8];   // 0x0000000141E11470

// Stands for the compiler's dynamic initializer (??__E) of the static array at 0x141E11470.
// 0x000000014002CEB0
void sub_000000014002CEB0()
{
    new (g_0000000141E11470) sub_000000014002CEB0_Element[8];
}

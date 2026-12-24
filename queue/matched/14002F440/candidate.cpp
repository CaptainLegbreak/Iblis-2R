inline void* operator new[](unsigned long long nSize, void* pWhere) { return pWhere; }

struct sub_000000014002F440_Element
{
    sub_000000014002F440_Element();   // 0x00000001400E9810

    void* pFirst; void* pSecond;
};

extern sub_000000014002F440_Element g_0000000141D22FE0[8];   // 0x0000000141D22FE0

// Stands for the compiler's dynamic initializer (??__E) of the static array at 0x141D22FE0.
// 0x000000014002F440
void sub_000000014002F440()
{
    new (g_0000000141D22FE0) sub_000000014002F440_Element[8];
}

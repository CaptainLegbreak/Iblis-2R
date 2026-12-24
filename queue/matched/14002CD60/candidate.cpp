inline void* operator new[](unsigned long long nSize, void* pWhere) { return pWhere; }

struct sub_000000014002CD60_Element
{
    sub_000000014002CD60_Element();   // 0x000000014006EA90

    char aData[0x3F];
};

extern sub_000000014002CD60_Element g_0000000141D22240[8];   // 0x0000000141D22240

// Stands for the compiler's dynamic initializer (??__E) of the static array at 0x141D22240.
// 0x000000014002CD60
void sub_000000014002CD60()
{
    new (g_0000000141D22240) sub_000000014002CD60_Element[8];
}

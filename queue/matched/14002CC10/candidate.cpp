inline void* operator new[](unsigned long long nSize, void* pWhere) { return pWhere; }

struct sub_000000014002CC10_Element
{
    sub_000000014002CC10_Element();   // 0x000000014006CE70

    int nValue;
};

extern sub_000000014002CC10_Element g_0000000141E11410[8];   // 0x0000000141E11410

// Stands for the compiler's dynamic initializer (??__E) of the static array at 0x141E11410.
// 0x000000014002CC10
void sub_000000014002CC10()
{
    new (g_0000000141E11410) sub_000000014002CC10_Element[8];
}

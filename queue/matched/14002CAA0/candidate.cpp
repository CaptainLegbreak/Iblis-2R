inline void* operator new[](unsigned long long nSize, void* pWhere) { return pWhere; }

struct sub_000000014002CAA0_Element
{
    sub_000000014002CAA0_Element();   // 0x0000000140063DF0

    void* pValue;
};

extern sub_000000014002CAA0_Element g_0000000141F71B98[3];   // 0x0000000141F71B98

// Stands for the compiler's dynamic initializer (??__E) of the static array at 0x141F71B98.
// 0x000000014002CAA0
void sub_000000014002CAA0()
{
    new (g_0000000141F71B98) sub_000000014002CAA0_Element[3];
}

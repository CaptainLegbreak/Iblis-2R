// The compiler's atexit destructor of a global type-erased callable: the low bit marks a heap-held object.
struct ICallable
{
    virtual void Destroy(unsigned int nFlags);
};
void sub_000000014005F1C0(void* pObject);   // 0x000000014005F1C0
extern unsigned long long g_00000001419EBAB8;   // 0x00000001419EBAB8

// 0x00000001415B1970
void sub_00000001415B1970()
{
    unsigned long long nValue = g_00000001419EBAB8;
    // non-original: a switch, because an if/else shares the early return's epilogue
    switch (nValue & 1)
    {
    case 0:
        nValue = (unsigned long long)&g_00000001419EBAB8;
        break;
    default:
        nValue &= ~1ull;
        if (!nValue)
            return;
    }
    ICallable* pCallable = (ICallable*)nValue;
    pCallable->Destroy(0);
    sub_000000014005F1C0(&g_00000001419EBAB8);
}

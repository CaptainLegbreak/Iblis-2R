struct Context_1413AC750;

struct ICallable_1413AC750
{
    virtual void Slot0();
    virtual void Invoke(int&& nValue, bool&& bFlag, Context_1413AC750& context);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1413AC750
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1413AC750* Get() { return bOnHeap ? (ICallable_1413AC750*)(nStorage & ~1ull) : (ICallable_1413AC750*)this; }

    void operator()(int nValue, bool bFlag, Context_1413AC750& context)
    {
        Get()->Invoke(static_cast<int&&>(nValue), static_cast<bool&&>(bFlag), context);
    }
};

struct Context_1413AC750
{
    char unk0x00[0x08];
};

struct Owner_1413AC750
{
    void* pVtbl;                            // 0x00
    Function_1413AC750 onChange;            // 0x08
    char unk0x10[0x30 - 0x10];
    Context_1413AC750 context;              // 0x30
};

// 0x00000001413AC750
void sub_00000001413AC750(Owner_1413AC750* pOwner, const int* pValue, const bool* pFlag)
{
    pOwner->onChange(*pValue, *pFlag, pOwner->context);
}

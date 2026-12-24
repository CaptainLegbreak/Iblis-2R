struct Context_14131D910;

struct ICallable_14131D910
{
    virtual void Slot0();
    virtual void Invoke(int&& nValue, bool&& bFlag, Context_14131D910& context);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_14131D910
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_14131D910* Get() { return bOnHeap ? (ICallable_14131D910*)(nStorage & ~1ull) : (ICallable_14131D910*)this; }

    void operator()(int nValue, bool bFlag, Context_14131D910& context)
    {
        Get()->Invoke(static_cast<int&&>(nValue), static_cast<bool&&>(bFlag), context);
    }
};

struct Context_14131D910
{
    char unk0x00[0x08];
};

struct Owner_14131D910
{
    void* pVtbl;                            // 0x00
    Function_14131D910 onChange;            // 0x08
    char unk0x10[0x30 - 0x10];
    Context_14131D910 context;              // 0x30
};

// 0x000000014131D910
void sub_000000014131D910(Owner_14131D910* pOwner, const int* pValue, const bool* pFlag)
{
    pOwner->onChange(*pValue, *pFlag, pOwner->context);
}

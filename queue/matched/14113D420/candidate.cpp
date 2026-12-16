struct sub_000000014113D420_Impl
{
    virtual void Slot0();
    virtual void Invoke(void* pArg1, void* pArg2);
};

// bc::function: a tagged pointer (bit 0: the implementation is on the heap) and 0x20 bytes of inline storage.
struct sub_000000014113D420_Function
{
    unsigned long long nTaggedPointer;     // 0x00
    int aStorage[8];                       // 0x08

    sub_000000014113D420_Impl* GetObject()
    {
        if (*reinterpret_cast<const unsigned char*>(this) & 1)
            return reinterpret_cast<sub_000000014113D420_Impl*>(nTaggedPointer & ~1ull);
        return reinterpret_cast<sub_000000014113D420_Impl*>(this);
    }
    explicit operator bool()
    {
        return GetObject() != nullptr;
    }
    void operator()(void* pArg1, void* pArg2)
    {
        GetObject()->Invoke(pArg1, pArg2);
    }
};

struct sub_000000014113D420_Owner
{
    char pad00[0x60];
    sub_000000014113D420_Function* pFunctions;   // 0x60
    unsigned long long nCount;                   // 0x68
};

// Calls every bound function in the list with the two arguments.
// 0x000000014113D420
void sub_000000014113D420(sub_000000014113D420_Owner* pOwner, void* pArg1, void* pArg2)
{
    for (unsigned long long i = 0; i < pOwner->nCount; ++i)
    {
        if (pOwner->pFunctions[i])
        {
            pOwner->pFunctions[i](pArg1, pArg2);
        }
    }
}

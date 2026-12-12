struct ICallable_141337F50
{
    virtual void Slot0();
    virtual unsigned long long Invoke(char*&& pData, unsigned long long&& nBytes);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141337F50
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141337F50* Get() { return bOnHeap ? (ICallable_141337F50*)(nStorage & ~1ull) : (ICallable_141337F50*)this; }

    unsigned long long operator()(char* pData, unsigned long long nBytes)
    {
        return Get()->Invoke(static_cast<char*&&>(pData), static_cast<unsigned long long&&>(nBytes));
    }
};

struct Callbacks_141337F50
{
    char unk0x00[0x80];
    Function_141337F50 onData;              // 0x80
};

struct Context_141337F50
{
    char unk0x00[0xE8];
    Callbacks_141337F50* pCallbacks;        // 0xE8
};

// 0x0000000141337F50
unsigned long long sub_0000000141337F50(char* pData, unsigned long long nSize, unsigned long long nCount, Context_141337F50* pContext)
{
    unsigned long long nBytes = nSize * nCount;
    Callbacks_141337F50* pCallbacks = pContext->pCallbacks;
    return pCallbacks->onData(pData, nBytes);
}

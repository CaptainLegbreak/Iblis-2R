struct ICallable_1412B14A0
{
    virtual void Slot0();
    virtual unsigned long long Invoke(char*&& pData, unsigned long long&& nBytes);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1412B14A0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1412B14A0* Get() { return bOnHeap ? (ICallable_1412B14A0*)(nStorage & ~1ull) : (ICallable_1412B14A0*)this; }

    unsigned long long operator()(char* pData, unsigned long long nBytes)
    {
        return Get()->Invoke(static_cast<char*&&>(pData), static_cast<unsigned long long&&>(nBytes));
    }
};

struct Callbacks_1412B14A0
{
    char unk0x00[0x80];
    Function_1412B14A0 onData;              // 0x80
};

struct Context_1412B14A0
{
    char unk0x00[0xE8];
    Callbacks_1412B14A0* pCallbacks;        // 0xE8
};

// 0x00000001412B14A0
unsigned long long sub_00000001412B14A0(char* pData, unsigned long long nSize, unsigned long long nCount, Context_1412B14A0* pContext)
{
    unsigned long long nBytes = nSize * nCount;
    Callbacks_1412B14A0* pCallbacks = pContext->pCallbacks;
    return pCallbacks->onData(pData, nBytes);
}

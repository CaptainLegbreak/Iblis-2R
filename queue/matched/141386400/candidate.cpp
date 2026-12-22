extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// The completion callback: called with an empty result and the message.
struct Callable_141386400
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(void** ppResult, String_140035890* pMessage);
};

// A tagged small-buffer function: the callable is inline, or on the heap when bit 0 is set.
struct Function_141386400
{
    Tagged14005F1C0 tTagged;      // 0x00

    Callable_141386400* Get() { return tTagged.bHeap ? (Callable_141386400*)(tTagged.nValue & ~1ull) : (Callable_141386400*)&tTagged; }
    void Reset()
    {
        if (Callable_141386400* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Request_141386400
{
    void* pVtbl;                            // 0x00
    IAllocator_415AEB00* pAllocator;        // 0x08
    char pad10[0x38 - 0x10];
    Function_141386400 tOnDone;             // 0x38
    char pad40[0x70 - 0x40];
    void* pBuffer;                          // 0x70
    char pad78[0x88 - 0x78];
    void* pPending;                         // 0x88

    void sub_0000000141386400(void* pId, const char* szMessage);
};

// Finishes the pending request with that id: frees its buffer, reports the message to the completion callback
// once, then clears the callback.
// 0x0000000141386400
void Request_141386400::sub_0000000141386400(void* pId, const char* szMessage)
{
    if (pId != pPending)
        return;
    void* p = pBuffer;
    pPending = nullptr;
    if (!p)
        return;
    pAllocator->Free(p);
    pBuffer = nullptr;
    if (!tOnDone.Get())
        return;
    {
        String_140035890 tMessage;
        sub_000000014005CDA0(&tMessage, szMessage, *szMessage ? strlen(szMessage) : 0);
        void* pResult = nullptr;
        tOnDone.Get()->Invoke(&pResult, &tMessage);
    }
    tOnDone.Reset();
}

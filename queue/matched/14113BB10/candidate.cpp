struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pThis, const char* pText, unsigned long long nSize);   // 0x000000014005CDA0
// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// A string with its characters inline while short; the top bit of the nCapacity word marks it as not owned.
struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char buffer[16];

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct StringBuf_14113BB10
{
    const void* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    char* pGetBegin;                    // 0x10
    char* pGetNext;                     // 0x18
    char* pGetEnd;                      // 0x20
    char* pPutBegin;                    // 0x28
    char* pPutNext;                     // 0x30
    char* pPutEnd;                      // 0x38
    String_140035890 tText;             // 0x40
    unsigned int nMode;                 // 0x68

    __forceinline void SetGet(char* pBegin, char* pNext, char* pEnd)
    {
        pGetEnd = pEnd;
        pGetNext = pNext;
        pGetBegin = pBegin;
    }
    __forceinline void SetPut(char* pBegin, char* pNext, char* pEnd)
    {
        pPutBegin = pBegin;
        pPutNext = pNext;
        pPutEnd = pEnd;
    }
};

struct Stream_14113BB10
{
    StringBuf_14113BB10* pBuf;
};

// Empties the stream's text and points its get and put areas back at the start.
// 0x000000014113BB10
void sub_000000014113BB10(Stream_14113BB10* pThis)
{
    StringBuf_14113BB10* pBuf = pThis->pBuf;
    String_140035890 tEmpty;
    sub_000000014005CDA0(&tEmpty, g_00000001415F6C40, 0);
    ((String_140088E90*)(&pBuf->tText))->MoveFrom(*(String_140088E90*)(&tEmpty));
    unsigned int nMode = pBuf->nMode;
    if (nMode & 8)
        pBuf->SetGet(pBuf->tText.pData, pBuf->tText.pData, pBuf->tText.pData + pBuf->tText.nSize);
    else
        pBuf->SetGet(0, 0, 0);
    if (nMode & 0x10)
        pBuf->SetPut(pBuf->tText.pData, pBuf->tText.pData, pBuf->tText.pData + (pBuf->tText.nCapacity & 0x7fffffffffffffffull));
    else
        pBuf->SetPut(0, 0, 0);
}

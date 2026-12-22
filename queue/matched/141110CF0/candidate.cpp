struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[16];                           // 0x18

    String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    ~String_140035890()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
    void* operator new(unsigned long long nSize) throw() { return GetAllocator()->Allocate(nSize, 16); }
    void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
    String_140035890& operator=(const String_140035890& tOther)
    {
        if (this != &tOther)
            sub_0000000140069E00(this, tOther.pData, tOther.nSize);
        return *this;
    }
};

inline String_140035890* Build() { String_140035890* p = new String_140035890; return p; }
inline String_140035890* Init(void* m) { String_140035890* p = (String_140035890*)m; p->nSize = 0; p->pData = p->aBuffer; p->nCapacity = 0x800000000000000Full; p->aBuffer[0] = 0; return p; }
struct Message_141110CF0
{
    char pad00[0x20];
    String_140035890* pText;                    // 0x20
    int nCase;                                  // 0x28

    void ClearValue()
    {
        switch (nCase)
        {
        case 0xB:
            delete pText;
            break;
        case 0xC:
            delete pText;
            break;
        case 0xD:
            delete pText;
            break;
        }
    }
    void SetText(const String_140035890& tText) __restrict;
};

// Sets the oneof's text field.
// 0x0000000141110CF0
void Message_141110CF0::SetText(const String_140035890& tText) __restrict
{
    if (nCase != 0xB)
    {
        ClearValue();
        nCase = 0xB;
        String_140035890* p = new String_140035890;
        // non-original: keeps the text complete before it is stored, as the original has it with a restricted this
        _ReadWriteBarrier();
        pText = p;
    }
    *pText = tText;
}

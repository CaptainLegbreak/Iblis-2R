struct String_140035890;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140C80CD0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
    unsigned long long nUnknown18;          // 0x18
    unsigned long long nUnknown20;          // 0x20
    unsigned long long nUnknown28;          // 0x28

    String_140C80CD0(const void* pText, unsigned long long nSize) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), reinterpret_cast<const char*>(pText), nSize); }
    ~String_140C80CD0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Span_140C80CD0
{
    const void* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

class Handler_140C80CD0
{
public:
    virtual void Slot0();
    virtual void Handle(const int* pKind, const String_140C80CD0* pText);
};

struct Owner_140C80CD0
{
    char pad00[0x08];
    unsigned long long nHandler;            // 0x08: a handler stored here, or a pointer to one with bit 0 set

    Handler_140C80CD0* GetHandler()
    {
        Handler_140C80CD0* pHandler = (Handler_140C80CD0*)&nHandler;
        if (*(unsigned char*)&nHandler & 1)
            pHandler = (Handler_140C80CD0*)(*(unsigned long long*)pHandler & ~1ull);
        return pHandler;
    }
};

// Copies the text and hands it to the owner's handler with kind 0 when *pFlag is set, else 10.
// 0x0000000140C80CD0
void sub_0000000140C80CD0(Owner_140C80CD0* pThis, const bool* pFlag, const Span_140C80CD0* pText)
{
    String_140C80CD0 tText(pText->pData, pText->nSize);
    int nKind = *pFlag ? 0 : 10;
    pThis->GetHandler()->Handle(&nKind, &tText);
}

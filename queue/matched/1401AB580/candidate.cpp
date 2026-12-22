// The string id of a herald's name: "HeraldName" followed by the herald's number, looked up in the string table
// (the patch table when it is in use); "HeraldName1"'s id when that name is not there.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005F130
// iblis: differs appends text to the string; the same registers as its definition's (string, text, length)

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String16_1401AB580
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    String16_1401AB580()
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x8000000000000010ull;
    }
    ~String16_1401AB580()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    template <unsigned long long N>
    void Assign(const char (&szText)[N])
    {
        sub_000000014005CEC0((String_140035890*)this, N - 1);
        memcpy(pData, szText, N - 1);
        pData[N - 1] = 0;
        nSize = N - 1;
    }
};

struct String_140BC5040
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    String_140BC5040(const char* pText, unsigned long long nLength);
    __forceinline ~String_140BC5040()
    {
        if (((unsigned long long)nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_140BC5040 sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040

__forceinline void Append_1401AB580(String16_1401AB580& tTo, const String_140BC5040& tText)
{
    sub_000000014005F130(&tTo, tText.pData, tText.nSize);
}

struct sub_00000001404C3BF0_Key
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08

    sub_00000001404C3BF0_Key(const char* p, unsigned long long n) : pFirst((void*)p), pSecond((void*)n) {}
};
unsigned short sub_00000001404C3BF0(sub_00000001404C3BF0_Key* pKey);   // 0x00000001404C3BF0

struct sub_00000001404C3BF0_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_00000001404C3BF0_Result
{
    sub_00000001404C3BF0_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_00000001404C3BF0_Table
{
    char aUnk00[0x20];
    sub_00000001404C3BF0_Result Find(const sub_00000001404C3BF0_Key& tKey);   // 0x00000001404C4480
    // iblis: differs non-original read-only lookup key reference view: Win64 both16B by-value and const-reference pass the same R8 pointer; key is local and unused after Find. No callee body or immutable-memory/clobber claim.
};

extern bool g_0000000141EDB11E;   // 0x0000000141EDB11E
extern sub_00000001404C3BF0_Table g_00000001419F95B0;   // 0x00000001419F95B0
extern sub_00000001404C3BF0_Table g_00000001419F95D0;   // 0x00000001419F95D0

__forceinline unsigned short StringId_1401AB580(sub_00000001404C3BF0_Key& tKey, const String16_1401AB580& tName, unsigned short nDefault)
{
    sub_00000001404C3BF0_Table* pTable = g_0000000141EDB11E ? &g_00000001419F95B0 : &g_00000001419F95D0;
    tKey.pFirst = tName.pData;
    tKey.pSecond = (void*)tName.nSize;
    sub_00000001404C3BF0_Result tResult = pTable->Find(tKey);
    if (tResult.pEntry)
        return tResult.pEntry->nValue;
    return nDefault;
}

// 0x00000001401AB580
unsigned short sub_00000001401AB580(int nHerald)
{
    String16_1401AB580 tName;
    tName.Assign("HeraldName");
    Append_1401AB580(tName, sub_0000000140BC5040(nHerald));

    sub_00000001404C3BF0_Key tKey("HeraldName1", 0xB);
    return StringId_1401AB580(tKey, tName, sub_00000001404C3BF0(&tKey));
}

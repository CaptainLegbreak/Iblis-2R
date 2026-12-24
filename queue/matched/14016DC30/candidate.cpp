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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
void sub_000000014005EEE0(void* pOwner, void* pData, __int64 nCount);   // 0x000000014005EEE0
// iblis: differs appends text to the string; the same registers as its definition's (string, text, length)

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String16_14016DC30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    String16_14016DC30()
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x8000000000000010ull;
    }
    ~String16_14016DC30()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    template <unsigned long long N>
    void Assign(const char (&szText)[N])
    {
        ((String_1400357E0*)this)->reserve(N - 1);
        memcpy(pData, szText, N - 1);
        pData[N - 1] = 0;
        nSize = N - 1;
    }
};

struct String_140B4AD00
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    String_140B4AD00(const char* pText, unsigned long long nLength);
    __forceinline ~String_140B4AD00()
    {
        if (((unsigned long long)nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
String_140B4AD00 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00

__forceinline void Append_14016DC30(String16_14016DC30& tTo, const String_140B4AD00& tText)
{
    sub_000000014005EEE0(&tTo, tText.pData, tText.nSize);
}

struct sub_0000000140477D10_Key
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08

    sub_0000000140477D10_Key(const char* p, unsigned long long n) : pFirst((void*)p), pSecond((void*)n) {}
};
unsigned short sub_0000000140477D10(sub_0000000140477D10_Key* pKey);   // 0x0000000140477D10

struct sub_0000000140477D10_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_0000000140477D10_Result
{
    sub_0000000140477D10_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_0000000140477D10_Table
{
    char aUnk00[0x20];
    sub_0000000140477D10_Result Find(const sub_0000000140477D10_Key& tKey);   // 0x0000000140478500
    // iblis: differs non-original read-only lookup key reference view: Win64 both16B by-value and const-reference pass the same R8 pointer; key is local and unused after Find. No callee body or immutable-memory/clobber claim.
};

extern bool g_0000000141DEBF76;   // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0;   // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0;   // 0x000000014190A3E0

__forceinline unsigned short StringId_14016DC30(sub_0000000140477D10_Key& tKey, const String16_14016DC30& tName, unsigned short nDefault)
{
    sub_0000000140477D10_Table* pTable = g_0000000141DEBF76 ? &g_000000014190A3C0 : &g_000000014190A3E0;
    tKey.pFirst = tName.pData;
    tKey.pSecond = (void*)tName.nSize;
    sub_0000000140477D10_Result tResult = pTable->Find(tKey);
    if (tResult.pEntry)
        return tResult.pEntry->nValue;
    return nDefault;
}

// 0x000000014016DC30
unsigned short sub_000000014016DC30(int nHerald)
{
    String16_14016DC30 tName;
    tName.Assign("HeraldName");
    Append_14016DC30(tName, sub_0000000140B4AD00(nHerald));

    sub_0000000140477D10_Key tKey("HeraldName1", 0xB);
    return StringId_14016DC30(tKey, tName, sub_0000000140477D10(&tKey));
}

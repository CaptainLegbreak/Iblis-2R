struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// non-original: the length goes to the callee as a class of one member; with a plain number the callback's own object
// is kept in rdi instead of rsi.
struct Length_140B95960
{
    unsigned long long n;

    Length_140B95960(unsigned long long nLength) : n(nLength) {}
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, Length_140B95960 nLength);   // 0x000000014005CDB0
// iblis: differs the length is passed as a class of one member
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct String_1400357E0
{
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct Array_1400E8220;
void sub_00000001400E8580(Array_1400E8220* pArray, const char* pFirst, const char* pLast);   // 0x00000001400E8580

struct Bytes_140B95960
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};

struct Array_1400E8220
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10  negative: the memory belongs to someone else

    Array_1400E8220() : pData(nullptr), nCount(0), nCapacity(0) {}
    explicit Array_1400E8220(const Bytes_140B95960& tBytes) : pData(nullptr), nCount(0), nCapacity(0)
    {
        sub_00000001400E8580(this, tBytes.pData, tBytes.pData + tBytes.nSize);
    }
    Array_1400E8220(Array_1400E8220&& tOther) : pData(tOther.pData), nCount(tOther.nCount), nCapacity(tOther.nCapacity) { tOther.nCapacity = 0; tOther.pData = nullptr; }
    ~Array_1400E8220()
    {
        if (nCapacity >= 0)
        {
            // non-original: the pointer sits in a small local struct; a plain local changes which register holds this
            struct Memory_140B95960 { char* p; };
            Memory_140B95960 tMemory;
            tMemory.p = pData;
            char*& p = tMemory.p;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};

struct IconCallbackBase
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const String_1400357E0& tFile, Array_1400E8220& tData);
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct IconCallback
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    IconCallbackBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IconCallbackBase*)(nValue & ~1ull) : (IconCallbackBase*)this;
    }
    void operator()(const String_1400357E0& tFile, Array_1400E8220 tData) { Get()->Invoke(tFile, tData); }
};

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Response_140B95960
{
    char _unk0x00[0x10];
    Bytes_140B95960 tBody;                  // 0x10
};

// The state of a pending icon download: who wants the file, and its name.
struct IconRequest_140B95960
{
    void* p0;                               // 0x00
    IconCallback tOnLoaded;                 // 0x08
    String_1400357E0 tFile;                 // 0x30

    void sub_0000000140B95960(const int& nError, int nUnused, Response_140B95960* const& pResponse);   // 0x0000000140B95960
};

// The answer to an icon download: hands the file's bytes on, or an empty name and no bytes when it failed.
// 0x0000000140B95960
void IconRequest_140B95960::sub_0000000140B95960(const int& nError, int nUnused, Response_140B95960* const& pResponse)
{
    IconCallback& tCall = tOnLoaded;
    if (nError != 0)
    {
        sub_0000000140B57020("BGSInterface", 4, "<>", 0, "Failed to download icons from %s. BGS Error: %d", tFile.pData, nError);
        tCall(String_1400357E0(g_0000000141568C30, 0), Array_1400E8220());
        return;
    }
    tCall(tFile, Array_1400E8220(pResponse->tBody));
}

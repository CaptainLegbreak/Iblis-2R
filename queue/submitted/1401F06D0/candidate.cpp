#include <string.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Text_1401F06D0
{
    const char* p;
    __forceinline Text_1401F06D0(const char* pText) : p(pText) {}
};

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { aBuffer[0] = 0; }
    ~String_1400357E0()
    {
        if (!bLocal)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    String_1400357E0& assign(Text_1401F06D0 tText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Argument_1401F06D0
{
    String_1400357E0 sName;                 // 0x00
    char unk0x28[0x10];
};
struct Command_1401F06D0
{
    char unk0x00[0x48];
    bool bUnk0x48;                          // 0x048
    char unk0x49[0x07];
    String_1400357E0 sName;                 // 0x050
    char unk0x78[0x30];
    String_1400357E0 sHelp;                 // 0x0A8
    char unk0xD0[0x30];
    Argument_1401F06D0* pArguments;         // 0x100
    unsigned long long nArguments;          // 0x108
    char unk0x110[0x08];
    void* pUnk0x118;                        // 0x118
    void* pUnk0x120;                        // 0x120
};
struct Entry_1401F06D0
{
    int nKind;                              // 0x000
    char szName[64];                        // 0x004
    char szHelp[64];                        // 0x044
    char aArguments[8][32];                 // 0x084
    char unk0x184[0x04];
    void* pUnk0x188;                        // 0x188
    void* pfnRun;                           // 0x190
    void* pUnk0x198;                        // 0x198
    void* pfnTranslate;                     // 0x1A0
    void* pChildren;                        // 0x1A8
    unsigned long long nChildren;           // 0x1B0
    bool bUnk0x1B8;                         // 0x1B8

    Entry_1401F06D0()
    {
        nKind = 1;
        memset(szName, 0, sizeof(szName));
        memset(aArguments, 0, sizeof(aArguments));
        memset(szHelp, 0, sizeof(szHelp));
        pUnk0x188 = nullptr;
        pfnRun = nullptr;
        pUnk0x198 = nullptr;
        pChildren = nullptr;
        nChildren = 0;
        bUnk0x1B8 = false;
    }
};
struct Array_00000001401F0BC0
{
    Entry_1401F06D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;

    __forceinline Entry_1401F06D0& EmplaceBack();
};
void sub_00000001401F0BC0(Array_00000001401F0BC0* pThis, unsigned long long nCount);   // 0x00000001401F0BC0
__forceinline Entry_1401F06D0& Array_00000001401F0BC0::EmplaceBack()
{
    if (nSize == nCapacity)
        sub_00000001401F0BC0(this, nCapacity + 1);
    Entry_1401F06D0* p = &pData[nSize];
    memset(p, 0, sizeof(Entry_1401F06D0));
    ++nSize;
    if (p)
        new (p) Entry_1401F06D0;
    return *p;
}
void sub_00000001401F1EC0(const char* szKey);   // 0x00000001401F1EC0
void sub_00000001401F2000(const char* text, char* destination, unsigned long long capacity);   // 0x00000001401F2000

static __forceinline unsigned long long BoundedLength(const char* pText, unsigned long long nLimit)
{
    const char* p = pText;
    const char* const pEnd = pText + nLimit;
    while (p < pEnd && *p)
        ++p;
    return p - pText;
}
static __forceinline unsigned long long Min(unsigned long long a, unsigned long long b) { return b < a ? b : a; }
template <unsigned long long N>
static __forceinline void CopyText(char (&aTo)[N], const String_1400357E0& sFrom)
{
    const unsigned long long nLength = BoundedLength(sFrom.pData, Min(sFrom.nSize, N));
    const unsigned long long n = Min(N - 1, nLength);
    memcpy(aTo, sFrom.pData, n);
    aTo[n] = 0;
}

// Adds what the command window needs of a command to the array.
// 0x00000001401F06D0
Entry_1401F06D0& sub_00000001401F06D0(const Command_1401F06D0* pCommand, Array_00000001401F0BC0* pEntries)
{
    Entry_1401F06D0& tEntry = pEntries->EmplaceBack();
    CopyText(tEntry.szName, pCommand->sName);
    const unsigned long long nArguments = Min(pCommand->nArguments, 8);
    String_1400357E0 sArgument;
    for (int i = 0; i < nArguments; ++i)
    {
        sArgument.assign("", 0);
        const unsigned long long nIndex = i;
        if (nIndex < pCommand->nArguments)
        {
            const String_1400357E0& sName = (pCommand->pArguments + nIndex)->sName; sArgument.assign(sName.pData, sName.nSize);
            CopyText(tEntry.aArguments[i], sArgument);
        }
    }
    CopyText(tEntry.szHelp, pCommand->sHelp);
    tEntry.pUnk0x188 = pCommand->pUnk0x118;
    tEntry.pfnRun = (void*)sub_00000001401F1EC0;
    tEntry.pUnk0x198 = pCommand->pUnk0x120;
    tEntry.pfnTranslate = (void*)sub_00000001401F2000;
    tEntry.bUnk0x1B8 = pCommand->bUnk0x48;
    return tEntry;
}

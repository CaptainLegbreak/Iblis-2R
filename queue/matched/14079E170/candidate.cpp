#include <string.h>
#include <emmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_14079E170
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    int nFlags;                             // 0x10
    int nUnknown14[3];                      // 0x14
    union
    {
        char szLocal[8];                    // 0x20
        const char* pExternal;
    };
    const char* Data() const { return nFlags < 0 ? pExternal : szLocal; }
};

Text_14079E170** sub_0000000140773860(Text_14079E170** pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_14079E170* pText)
{
    if (pText && _InterlockedExchangeAdd(&pText->nRefs, -1) == 1)
    {
        pText->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pText, 0);
        else
            sub_0000000140771F10(pText, 0);
    }
}

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_140774530
{
    unsigned char aHeader[16];                // 0x00
    unsigned int nFlags;                      // 0x10, length in the low 30 bits
    unsigned char pad14[12];
    union                                     // 0x20
    {
        const char* pExternal;
        char aStorage[16];
    };

    int GetLength() const { return nFlags & 0x3FFFFFFF; }
    const char* GetData() const
    {
        const char* pText = aStorage;
        if (nFlags & 0x80000000)
            pText = pExternal;
        return pText;
    }
};

struct Text_140774530
{
    const TextBlock_140774530* pBlock;
};

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_140774530(const char* pB, const char* pA, int n)
{
    if (pA == pB)
        return true;
    if (*pA != *pB)
        return false;
    const __m128i* pBlockA = (const __m128i*)pA;
    const __unaligned __m128i* pBlockB = (const __unaligned __m128i*)pB;
    while (n >= 16)
    {
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) != 0xFFFF)
            return false;
        n -= 16;
        ++pBlockA;
        ++pBlockB;
    }
    if (n == 0)
        return true;
    return ~(_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) | (0xFFFFFFFFu << n)) == 0;
}

// Tells whether two shared strings hold the same text; a missing one equals an empty one.
// The body is here because the compiler of the original knew which registers it leaves alone.
// 0x0000000140774530
static __declspec(noinline) bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB)
{
    _ReadWriteBarrier();                    // makes no instruction; the original calls it as a function that may write memory
    const TextBlock_140774530* pA = tA.pBlock;
    const TextBlock_140774530* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_140774530(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

struct Index_14079E170
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320

struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// A counted text.
struct String_14079E170
{
    Text_14079E170* pText;                  // 0x00

    String_14079E170() : pText(nullptr) {}
    ~String_14079E170()
    {
        Text_14079E170* pOld = pText;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            Text_14079E170* p = pText;
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    String_14079E170& operator=(const String_14079E170& tOther)
    {
        sub_00000001405AD780((SharedRef_00000001405A5060*)this, (Shared_00000001405A5060*)tOther.pText);
        return *this;
    }
    bool operator==(const String_14079E170& tOther) const
    {
        return sub_0000000140774530(*(const Text_140774530*)this, *(const Text_140774530*)&tOther);
    }
};

struct Entry_14079E170
{
    const char* szName;                     // 0x00
    String_14079E170 tValue;                 // 0x08
};

struct Enum_14079E170
{
    const Entry_14079E170* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_14079E170 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_14079E170{ i };
        }
        return (*(Index_14079E170*)&g_0000000141C48F60);
    }
    Index_14079E170 FindValue(const String_14079E170& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const String_14079E170& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_14079E170{ i };
        }
        return (*(Index_14079E170*)&g_0000000141C48F60);
    }
};

__declspec(noalias) unsigned int sub_00000001407A6800(const char* pText, unsigned int nLength, unsigned int nType, SharedRef_00000001405A5060* pValue, unsigned int* pFlags);   // 0x00000001407A6800
__declspec(noalias) String_14079E170* sub_0000000140773DA0(String_14079E170* pValue);   // 0x0000000140773DA0
void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160

// Reads a named value of an enumeration or a text. Returns the number of characters read, 0 on an error.
// 0x000000014079E170
unsigned int sub_000000014079E170(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, String_14079E170* pValue, const Enum_14079E170* pEnum)
{
    nType = 0;                              // the linker folded this argument to a constant
    if (pEnum)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141CF8320[c] & 0x880); c = pText[nName])
            ++nName;
        Index_14079E170 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_14079E170*)&g_0000000141C48F60).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    Text_14079E170* pNewName;
    String_14079E170 tValue;
    String_14079E170* const pOut = pEnum ? &tValue : pValue;
    unsigned int nRead = sub_00000001407A6800(pText, nLength, nType, reinterpret_cast<SharedRef_00000001405A5060*>(pOut), pFlags);
    sub_0000000140773DA0(pOut);
    if (pEnum)
    {
        Text_14079E170* pName = nullptr;
        if (nRead)
        {
            Index_14079E170 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_14079E170*)&g_0000000141C48F60).nValue)
            {
                *pValue = tValue;
                return nRead;
            }
            pName = *sub_0000000140773860(&pNewName, pText, nRead);
            if (pName)
                _InterlockedIncrement(&pName->nRefs);
            Release(pNewName);
        }
        sub_0000000140795160(pFlags, (void*)"Text loader: Unexpected enum value: \"%s\"", pName ? pName->Data() : nullptr);
        Release(pName);
        nRead = 0;
    }
    return nRead;
}

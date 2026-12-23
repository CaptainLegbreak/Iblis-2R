#include <string.h>
#include <emmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_14080F290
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

Text_14080F290** sub_00000001407E4980(Text_14080F290** pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_14080F290* pText)
{
    if (pText && _InterlockedExchangeAdd(&pText->nRefs, -1) == 1)
    {
        pText->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pText, 0);
        else
            sub_00000001407E3030(pText, 0);
    }
}

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_1407E5650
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

struct Text_1407E5650
{
    const TextBlock_1407E5650* pBlock;
};

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_1407E5650(const char* pB, const char* pA, int n)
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
// 0x00000001407E5650
static __declspec(noinline) bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB)
{
    _ReadWriteBarrier();                    // makes no instruction; the original calls it as a function that may write memory
    const TextBlock_1407E5650* pA = tA.pBlock;
    const TextBlock_1407E5650* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_1407E5650(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

struct Index_14080F290
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530

struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A counted text.
struct String_14080F290
{
    Text_14080F290* pText;                  // 0x00

    String_14080F290() : pText(nullptr) {}
    ~String_14080F290()
    {
        Text_14080F290* pOld = pText;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            Text_14080F290* p = pText;
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    String_14080F290& operator=(const String_14080F290& tOther)
    {
        sub_000000014061D0E0((SharedRef_0000000140614050*)this, (Shared_0000000140614050*)tOther.pText);
        return *this;
    }
    bool operator==(const String_14080F290& tOther) const
    {
        return sub_00000001407E5650(*(const Text_1407E5650*)this, *(const Text_1407E5650*)&tOther);
    }
};

struct Entry_14080F290
{
    const char* szName;                     // 0x00
    String_14080F290 tValue;                 // 0x08
};

struct Enum_14080F290
{
    const Entry_14080F290* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_14080F290 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_14080F290{ i };
        }
        return (*(Index_14080F290*)&g_0000000141D38140);
    }
    Index_14080F290 FindValue(const String_14080F290& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const String_14080F290& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_14080F290{ i };
        }
        return (*(Index_14080F290*)&g_0000000141D38140);
    }
};

__declspec(noalias) unsigned int sub_0000000140817920(const char* pText, unsigned int nLength, unsigned int nType, SharedRef_0000000140614050* pValue, unsigned int* pFlags);   // 0x0000000140817920
__declspec(noalias) String_14080F290* sub_00000001407E4EC0(String_14080F290* pValue);   // 0x00000001407E4EC0
void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// Reads a named value of an enumeration or a text. Returns the number of characters read, 0 on an error.
// 0x000000014080F290
unsigned int sub_000000014080F290(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, String_14080F290* pValue, const Enum_14080F290* pEnum)
{
    nType = 0;                              // the linker folded this argument to a constant
    if (pEnum)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141DE7530[c] & 0x880); c = pText[nName])
            ++nName;
        Index_14080F290 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_14080F290*)&g_0000000141D38140).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    Text_14080F290* pNewName;
    String_14080F290 tValue;
    String_14080F290* const pOut = pEnum ? &tValue : pValue;
    unsigned int nRead = sub_0000000140817920(pText, nLength, nType, reinterpret_cast<SharedRef_0000000140614050*>(pOut), pFlags);
    sub_00000001407E4EC0(pOut);
    if (pEnum)
    {
        Text_14080F290* pName = nullptr;
        if (nRead)
        {
            Index_14080F290 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_14080F290*)&g_0000000141D38140).nValue)
            {
                *pValue = tValue;
                return nRead;
            }
            pName = *sub_00000001407E4980(&pNewName, pText, nRead);
            if (pName)
                _InterlockedIncrement(&pName->nRefs);
            Release(pNewName);
        }
        sub_0000000140806280(pFlags, (void*)"Text loader: Unexpected enum value: \"%s\"", pName ? pName->Data() : nullptr);
        Release(pName);
        nRead = 0;
    }
    return nRead;
}

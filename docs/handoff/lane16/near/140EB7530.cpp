#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct Ref;
__declspec(noalias) void sub_0000000140773EC0(Ref* pString);   // 0x0000000140773EC0
void sub_000000014077F0A0(const char* sz);   // 0x000000014077F0A0
struct String_140773B60;
__declspec(noalias) void sub_0000000140773B60(String_140773B60** pString);   // 0x0000000140773B60
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x00000001405AD780
__declspec(noinline) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared)
{
    Shared_00000001405A5060* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        pShared->AddRef();
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && (*(std::atomic<int>*)&pOld->nRefs)-- == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
    }
}
__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

// Holds a counted object.
struct Ref_140EB7530
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140EB7530() : pShared(nullptr) {}
    __forceinline Ref_140EB7530(const Ref_140EB7530& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140EB7530()
    {
        if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140EB7530
{
    Ref_140EB7530 tRef;                     // 0x00

    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
    __forceinline bool IsEmpty() const
    {
        const char* sz = Data();
        return !sz || !*sz;
    }
    // The characters to write to, once no other text shares them.
    __forceinline char* Writable()
    {
        if (tRef.pShared == nullptr)
            return nullptr;
        sub_0000000140773EC0((Ref*)this);
        return (char*)tRef->Data();
    }
    __forceinline void Append(const char* sz, unsigned int n)
    {
        if (*sz)
            sub_0000000140773F70((SharedRef_00000001405A5060*)this, sz, n);
    }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_140EB7530& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}


#include <emmintrin.h>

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
// 0x0000000140774530
__declspec(noinline) bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB)
{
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

struct Ref_0000000140F17E50;
typedef void (*Redirect_140EB7530)(void* pObject, Text_140EB7530& tPath, bool& bFlag, int* pnAlign);
struct Registry_0000000140F17E50
{
    unsigned char pad00[0x40];
    void* pRedirectObject;                  // 0x40
    Redirect_140EB7530 pRedirect;                   // 0x48

    __forceinline bool HasRedirect() const { return pRedirectObject != nullptr || pRedirect != nullptr; }
};

// Puts a path in order, and lets the registry's callback give another one, with its flag.
// 0x0000000140EB7530
void sub_0000000140EB7530(Registry_0000000140F17E50* pRegistry, Ref_0000000140F17E50* pSource, bool* pbFlag, int* pnAlign)
{
    Text_140EB7530& tSource = *(Text_140EB7530*)pSource;
    Text_140EB7530 tPath = tSource;
    Tidy(tPath);
    if (pRegistry->HasRedirect())
    {
        Text_140EB7530 tNew = tPath;
        bool bNew = *pbFlag;
        pRegistry->pRedirect(pRegistry->pRedirectObject, tNew, bNew, pnAlign);
        if (!sub_0000000140774530((const Text_140774530&)tNew, (const Text_140774530&)tPath))
        {
            Tidy(tNew);
            sub_00000001405AD780((SharedRef_00000001405A5060*)&tPath, tNew.tRef.pShared);
        }
        *pbFlag = bNew;
    }
    sub_00000001405AD780((SharedRef_00000001405A5060*)&tSource, tPath.tRef.pShared);
}

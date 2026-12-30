#include <string.h>
#include <new>
struct Allocator_140AD6670
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* p);             // 0x20
};
Allocator_140AD6670* sub_0000000140AB60C0();   // 0x0000000140AB60C0
// iblis: differs only the allocator interface (Free at slot 4) is used here
struct Object_1435472B0;
void sub_0000000140B54620(Object_1435472B0* pString, unsigned int nIndex, void* pText, int nLength);   // 0x0000000140B54620
struct Array_140AB8090;
void sub_0000000140AB8090(Array_140AB8090* pArray, unsigned int nCapacity);   // 0x0000000140AB8090
// "b:256K*=z"
extern const char g_00000001415C0FD0[];   // 0x00000001415C0FD0

#pragma pack(push, 4)
// A 16-byte key and a size.
struct Key_140AD6670
{
    unsigned long long aData[2];            // 0x00
    unsigned int nSize;                     // 0x10

    Key_140AD6670() : aData{}, nSize(0) {}
};
#pragma pack(pop)

// A string: up to 23 characters in place, which the low bit of the allocator pointer says.
struct String_140AD6670
{
    unsigned long long nAllocator;          // 0x00
    union
    {
        char aText[24];                     // 0x08
        void* pText;
    };

    static bool IsEmbedded(const unsigned long long* p) { return (*p & 1) == 1; }
    Allocator_140AD6670* GetAllocator() const { return (Allocator_140AD6670*)(nAllocator & ~1ull); }
    String_140AD6670(const char* sz, Allocator_140AD6670* pAllocator = sub_0000000140AB60C0())
    {
        aText[0] = 0;
        aText[23] = 23;
        nAllocator = (unsigned long long)pAllocator | 1;
        sub_0000000140B54620((Object_1435472B0*)this, 0, (void*)sz, (int)strlen(sz));
    }
    __forceinline ~String_140AD6670()
    {
        if (!IsEmbedded(&nAllocator))
            GetAllocator()->Free(pText);
    }
};

struct Entry_140AD6670
{
    Key_140AD6670 tKey;                     // 0x00
    Key_140AD6670 tOther;                   // 0x14
    String_140AD6670 tSpec;                 // 0x28

    __forceinline Entry_140AD6670() : tSpec(g_00000001415C0FD0) {}
};

struct Array_140AD6670
{
    void* p00;                              // 0x00
    Entry_140AD6670* pData;                 // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14
};

static inline void Destroy(Entry_140AD6670* p, unsigned int n)
{
    for (unsigned int i = 0; i < n; ++i)
        p[i].~Entry_140AD6670();
}

// Sets the number of entries: destroys the ones past it, or adds new ones.
// 0x0000000140AD6670
void sub_0000000140AD6670(Array_140AD6670* pArray, unsigned int nCount)
{
    if (nCount < pArray->nCount)
        Destroy(&pArray->pData[nCount], pArray->nCount - nCount);
    else
    {
        if (nCount > pArray->nCapacity)
            sub_0000000140AB8090((Array_140AB8090*)pArray, nCount);
        for (unsigned int i = pArray->nCount; i < nCount; ++i)
            new (&pArray->pData[i]) Entry_140AD6670;
    }
    pArray->nCount = nCount;
}

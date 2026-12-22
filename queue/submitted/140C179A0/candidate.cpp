// iblis: std:c++17
// compiles a list of patterns and keeps the ones that compile; says which do not
#include <new>
struct IMemory_140C179A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140C179A0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140C179A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140C179A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

typedef void* Entry_140C179A0;

struct Vector_140C179A0
{
    Entry_140C179A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140C179A0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140C179A0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140C179A0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140C179A0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_140C179A0* p, Entry_140C179A0* pEnd, Entry_140C179A0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_140C179A0* const pNew = static_cast<Entry_140C179A0*>(Allocate(nNew * sizeof(Entry_140C179A0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140C179A0& tValue);
};

__forceinline void Vector_140C179A0::PushBack(const Entry_140C179A0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140C179A0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

struct Owner_140C179A0
{
    char a00[0x90];                         // 0x00
    Vector_140C179A0 tPatterns;                           // 0x90

    void Compile(const char** ppPatterns, unsigned int nCount);
};
void* sub_00000001412D58A0(const char* pPattern, int nOptions, int* pnError, const char** ppError, int* pnErrorAt, const unsigned char* pTables);   // 0x00000001412D58A0
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140BD1C10(const char* pFile, int nLevel, const char* pChannel, int nLine, const char* pFormat, ...);   // 0x0000000140BD1C10
extern const char g_000000014178CE88[];   // 0x000000014178CE88
extern const char g_00000001417174C0[];   // 0x00000001417174C0
extern const char g_000000014178CCC0[];   // 0x000000014178CCC0

// 0x0000000140C179A0
void Owner_140C179A0::Compile(const char** ppPatterns, unsigned int nCount)
{
    tPatterns.nSize = 0;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const char* pError;
        int nErrorAt;
        void* pPattern = sub_00000001412D58A0(ppPatterns[i], 0x801, nullptr, &pError, &nErrorAt, nullptr);
        if (!pPattern)
            sub_0000000140BD1C10(g_000000014178CE88, 4, g_00000001417174C0, 0, g_000000014178CCC0, ppPatterns[i], pError);
        else
            tPatterns.PushBack(pPattern);
    }
}

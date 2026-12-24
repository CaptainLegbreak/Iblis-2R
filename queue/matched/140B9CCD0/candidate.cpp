// iblis: std:c++17
// compiles a list of patterns and keeps the ones that compile; says which do not
#include <new>
struct IMemory_140B9CCD0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140B9CCD0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140B9CCD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140B9CCD0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

typedef void* Entry_140B9CCD0;

struct Vector_140B9CCD0
{
    Entry_140B9CCD0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140B9CCD0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140B9CCD0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140B9CCD0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140B9CCD0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_140B9CCD0* p, Entry_140B9CCD0* pEnd, Entry_140B9CCD0* pTo)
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
            Entry_140B9CCD0* const pNew = static_cast<Entry_140B9CCD0*>(Allocate(nNew * sizeof(Entry_140B9CCD0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140B9CCD0& tValue);
};

__forceinline void Vector_140B9CCD0::PushBack(const Entry_140B9CCD0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140B9CCD0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

struct Owner_140B9CCD0
{
    char a00[0x90];                         // 0x00
    Vector_140B9CCD0 tPatterns;                           // 0x90

    void Compile(const char** ppPatterns, unsigned int nCount);
};
void* sub_0000000141250D50(const char* pPattern, int nOptions, int* pnError, const char** ppError, int* pnErrorAt, const unsigned char* pTables);   // 0x0000000141250D50
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140B57020(const char* pFile, int nLevel, const char* pChannel, int nLine, const char* pFormat, ...);   // 0x0000000140B57020

// 0x0000000140B9CCD0
void Owner_140B9CCD0::Compile(const char** ppPatterns, unsigned int nCount)
{
    tPatterns.nSize = 0;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const char* pError;
        int nErrorAt;
        void* pPattern = sub_0000000141250D50(ppPatterns[i], 0x801, nullptr, &pError, &nErrorAt, nullptr);
        if (!pPattern)
            sub_0000000140B57020("ClientChatService", 4, "<>", 0, "Failed to compile regex pattern \"%s\" error: \"%s\"", ppPatterns[i], pError);
        else
            tPatterns.PushBack(pPattern);
    }
}

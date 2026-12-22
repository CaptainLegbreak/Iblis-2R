#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417A3F88[];   // 0x00000001417A3F88

struct Message_0000000140D6AFA0
{
    void MergeFrom(const Message_0000000140D6AFA0& from);   // 0x0000000140D6AFA0
};

struct Message_140D6A0F0;
void sub_0000000140D6A0F0(Message_140D6A0F0* pMessage);   // 0x0000000140D6A0F0

// The player-activity message as stored in the list: constructed empty, filled by MergeFrom, destroyed out of line.
struct ActivityMessage_140C942F0
{
    const void* pVtbl;                      // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    unsigned int n38;                       // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58

    ActivityMessage_140C942F0()
    {
        n08 = 0;
        pVtbl = g_00000001417A3F88;
        n28 = 0;
        n30 = 0;
        n38 = 0;
        n10 = 0;
        p18 = nullptr;
        p20 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        p58 = nullptr;
    }

    ActivityMessage_140C942F0(const ActivityMessage_140C942F0& other) : ActivityMessage_140C942F0()
    {
        reinterpret_cast<Message_0000000140D6AFA0*>(this)->MergeFrom(*reinterpret_cast<const Message_0000000140D6AFA0*>(&other));
    }

    ~ActivityMessage_140C942F0()
    {
        sub_0000000140D6A0F0(reinterpret_cast<Message_140D6A0F0*>(this));
    }
};

// One list entry: the message and an int.
struct ActivityEntry_140C942F0
{
    ActivityMessage_140C942F0 tMessage;     // 0x00
    int nValue = 0;                         // 0x60
};

// The engine's vector: data, count, and a capacity whose top bit marks storage it does not own.
template <typename T>
struct EngineVector_140C942F0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nRaw;                     // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
        {
            T* pFirst = pData + nCount;
            T* pLast = pData + nSize;
            for (T* p = pFirst; p != pLast; ++p)
                p->~T();
            nSize = pFirst - pData;
        }
        else if (nCount > nSize)
        {
            if (nCount > nCapacity)
            {
                unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
                if (nNewCapacity < nCount)
                    nNewCapacity = nCount;
                unsigned long long nOldRaw = static_cast<unsigned long long>(nRaw);
                nRaw = nOldRaw ^ ((nOldRaw ^ nNewCapacity) & 0x7FFFFFFFFFFFFFFFull);
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                auto pfnAlloc = pAllocator->pVtbl->Alloc;
                T* pNewData = static_cast<T*>(pfnAlloc(pAllocator, nNewCapacity * sizeof(T), 16));
                T* pOut = pNewData;
                for (T *pOld = pData, *pEnd = pData + nSize; pOld != pEnd; ++pOld, ++pOut)
                    new (pOut) T(*pOld);
                for (T *pOld = pData, *pEnd = pData + nSize; pOld != pEnd; ++pOld)
                    pOld->~T();
                if (nRaw >= 0)
                {
                    T* pOld = pData;
                    IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
                    pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
                }
                pData = pNewData;
                bNotOwned = 0;
            }
            for (T *p = pData + nSize, *pEnd = pData + nCount; p != pEnd; ++p)
                new (p) T();
            nSize = nCount;
        }
    }
};

// 0x0000000140C942F0
void sub_0000000140C942F0(EngineVector_140C942F0<ActivityEntry_140C942F0>* pVector, unsigned long long nCount)
{
    pVector->Resize(nCount);
}

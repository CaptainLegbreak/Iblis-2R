#include <cstring>
#include <new>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2Object141193D00Strc;
void sub_0000000141193D00(D2Object141193D00Strc* pObject);   // 0x0000000141193D00
extern void* g_00000001417CC910[];   // 0x00000001417CC910

// The generated protobuf message of 0x1410ED3D0.
struct Value_1410ED3D0
{
    void** pVtbl;                        // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20

    Value_1410ED3D0(const Value_1410ED3D0& from)
        : pVtbl(g_00000001417CC910), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    ~Value_1410ED3D0() { sub_0000000141193D00((D2Object141193D00Strc*)this); }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field2_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Value_1410ED3D0& from);   // 0x00000001411943E0
};

template <class T>
inline T* CopyRange_1410F1980(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) T(*pFirst);
    return pDest;
}

struct ValueVector_1410F1980
{
    Value_1410ED3D0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    // Copies [pFirst, pLast) into new storage of exactly that size.
    void Assign(const Value_1410ED3D0* pFirst, const Value_1410ED3D0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        pData = (Value_1410ED3D0*)pfnAllocate(pAllocator, nCount * sizeof(Value_1410ED3D0), 16);
        nCapacity = nCount;
        bNotOwned = 0;
        Value_1410ED3D0* pDest = pData;
        CopyRange_1410F1980(pFirst, pLast, pDest);
        nSize = nCount;
    }
    ValueVector_1410F1980(const Value_1410ED3D0* pFirst, unsigned long long nCount)
        : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
    {
        Assign(pFirst, pFirst + nCount);
    }
    ~ValueVector_1410F1980()
    {
        for (Value_1410ED3D0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            (*(void (***)(Value_1410ED3D0*, int))p)[0](p, 0);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Argument_1410F3CD0;
struct Event_1410F3CD0
{
    char pad00[0x28];

    void Broadcast(Argument_1410F3CD0& tA, Argument_1410F3CD0& tB);   // 0x00000001410F3CD0
};
struct Key_1410F1980
{
    char pad00[0x20];
    char tUser[0x38 - 0x20];                // 0x20
    unsigned int n38;                       // 0x38
    unsigned int n3C;                       // 0x3C
    unsigned int n40;                       // 0x40
};

struct Value_1410F1980;

struct Node_1410F1980
{
    char pad00[0x50];
    Value_1410F1980* pValue;                // 0x50
};

struct Found_1410F1980
{
    Node_1410F1980* pNode;                  // 0x00
    void* pOwner;                           // 0x08
    void* pBucket;                          // 0x10
    void* p18;
    void* p20;
};

struct Table_1410F1980
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void Find(Found_1410F1980* pFound, Key_1410F1980* pKey);   // 0x00000001411368D0
};

struct Owner_1410F1980
{
    char pad00[0x20];
    Table_1410F1980 tTable;                 // 0x20
};

struct Object_1410F1980
{
    char pad00[0x68];
    Owner_1410F1980* pOwner;                // 0x68
    char pad70[0x128 - 0x70];
    Event_1410F3CD0 tEvent;                 // 0x128
};

__forceinline ValueVector_1410F1980 Make_1410F1980(const Value_1410ED3D0& t)
{
    const Value_1410ED3D0 tMessage(t);
    return ValueVector_1410F1980(&tMessage, 1);
}
void sub_00000001411358D0(Value_1410F1980* pValue, const Value_1410ED3D0* pMessage);   // 0x00000001411358D0

// Hands a message to what is stored under the key and tells the listeners, with a list of that one message.
// 0x00000001410F1980
void sub_00000001410F1980(Object_1410F1980* pObject, Key_1410F1980* pKey, const Value_1410ED3D0* pMessage)
{
    Argument_1410F3CD0& tUser = (Argument_1410F3CD0&)pKey->tUser;
    if (!(pKey->n40 & 0xFFFFFF00) && pKey->n40 != 0 && pKey->n3C != 0 && pKey->n38 != 0)
    {
        Found_1410F1980 tFound;
        pObject->pOwner->tTable.Find(&tFound, pKey);
        if (tFound.pNode && tFound.pNode->pValue)
        {
            sub_00000001411358D0(tFound.pNode->pValue, pMessage);
            ValueVector_1410F1980 tList(&(const Value_1410ED3D0&)Value_1410ED3D0(*pMessage), 1);
            pObject->tEvent.Broadcast(tUser, (Argument_1410F3CD0&)tList);
        }
    }
}

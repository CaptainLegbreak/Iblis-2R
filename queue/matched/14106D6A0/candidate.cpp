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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2Object14110F640Strc;
void sub_000000014110F640(D2Object14110F640Strc* pObject);   // 0x000000014110F640
extern void* g_00000001416DF278[];   // 0x00000001416DF278

// The generated protobuf message of 0x1410690F0.
struct Value_1410690F0
{
    void** pVtbl;                        // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20

    Value_1410690F0(const Value_1410690F0& from)
        : pVtbl(g_00000001416DF278), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    ~Value_1410690F0() { sub_000000014110F640((D2Object14110F640Strc*)this); }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field2_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Value_1410690F0& from);   // 0x000000014110FD20
};

template <class T>
inline T* CopyRange_14106D6A0(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) T(*pFirst);
    return pDest;
}

struct ValueVector_14106D6A0
{
    Value_1410690F0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    // Copies [pFirst, pLast) into new storage of exactly that size.
    void Assign(const Value_1410690F0* pFirst, const Value_1410690F0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        pData = (Value_1410690F0*)pfnAllocate(pAllocator, nCount * sizeof(Value_1410690F0), 16);
        nCapacity = nCount;
        bNotOwned = 0;
        Value_1410690F0* pDest = pData;
        CopyRange_14106D6A0(pFirst, pLast, pDest);
        nSize = nCount;
    }
    ValueVector_14106D6A0(const Value_1410690F0* pFirst, unsigned long long nCount)
        : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
    {
        Assign(pFirst, pFirst + nCount);
    }
    ~ValueVector_14106D6A0()
    {
        for (Value_1410690F0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            (*(void (***)(Value_1410690F0*, int))p)[0](p, 0);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Argument_14106F9F0;
struct Event_14106F9F0
{
    char pad00[0x28];

    void Broadcast(Argument_14106F9F0& tA, Argument_14106F9F0& tB);   // 0x000000014106F9F0
};
struct Key_14106D6A0
{
    char pad00[0x20];
    char tUser[0x38 - 0x20];                // 0x20
    unsigned int n38;                       // 0x38
    unsigned int n3C;                       // 0x3C
    unsigned int n40;                       // 0x40
};

struct Value_14106D6A0;

struct Node_14106D6A0
{
    char pad00[0x50];
    Value_14106D6A0* pValue;                // 0x50
};

struct Found_14106D6A0
{
    Node_14106D6A0* pNode;                  // 0x00
    void* pOwner;                           // 0x08
    void* pBucket;                          // 0x10
    void* p18;
    void* p20;
};

struct Table_14106D6A0
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void Find(Found_14106D6A0* pFound, Key_14106D6A0* pKey);   // 0x00000001410B2290
};

struct Owner_14106D6A0
{
    char pad00[0x20];
    Table_14106D6A0 tTable;                 // 0x20
};

struct Object_14106D6A0
{
    char pad00[0x68];
    Owner_14106D6A0* pOwner;                // 0x68
    char pad70[0x128 - 0x70];
    Event_14106F9F0 tEvent;                 // 0x128
};

__forceinline ValueVector_14106D6A0 Make_14106D6A0(const Value_1410690F0& t)
{
    const Value_1410690F0 tMessage(t);
    return ValueVector_14106D6A0(&tMessage, 1);
}
void sub_00000001410B1290(Value_14106D6A0* pValue, const Value_1410690F0* pMessage);   // 0x00000001410B1290

// Hands a message to what is stored under the key and tells the listeners, with a list of that one message.
// 0x000000014106D6A0
void sub_000000014106D6A0(Object_14106D6A0* pObject, Key_14106D6A0* pKey, const Value_1410690F0* pMessage)
{
    Argument_14106F9F0& tUser = (Argument_14106F9F0&)pKey->tUser;
    if (!(pKey->n40 & 0xFFFFFF00) && pKey->n40 != 0 && pKey->n3C != 0 && pKey->n38 != 0)
    {
        Found_14106D6A0 tFound;
        pObject->pOwner->tTable.Find(&tFound, pKey);
        if (tFound.pNode && tFound.pNode->pValue)
        {
            sub_00000001410B1290(tFound.pNode->pValue, pMessage);
            ValueVector_14106D6A0 tList(&(const Value_1410690F0&)Value_1410690F0(*pMessage), 1);
            pObject->tEvent.Broadcast(tUser, (Argument_14106F9F0&)tList);
        }
    }
}

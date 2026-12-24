// iblis: std:c++17
#include <new>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline void FreeText(char* pText)
{
    sub_0000000140B3AC60()->Free(pText);
}

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText) { sub_000000014005CDB0(this, pText, *pText ? strlen(pText) : 0); }
    ~String_1400357E0()
    {
        if (!bNotOwned)
            FreeText(pData);
    }
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Object_1412FC6C0;
struct Handle_1412FD5E0;
struct FunctionStorage;
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// What to do with an answer: the object it is for and the request's id.
struct Handler_1412FC6C0
{
    Object_1412FC6C0* pObject;              // 0x00
    unsigned long long nId;                 // 0x08
};

struct FunctionImpl_1412FD5C0 : FunctionImplBase   // vtable 0x0000000141715038
{
    Handler_1412FC6C0 tHandler;             // 0x08

    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;                 // 0x00000001412FD5E0
    void GetTypeInfo() override;            // 0x000000014005F0C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001412FD5C0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;         // 0x00000001412FD5C0
    FunctionImpl_1412FD5C0(const Handler_1412FC6C0& t) : tHandler(t) {}
};

// A function object kept in place, or outside with the lowest bit of the pointer set.
struct Storage_14006E5A0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
        unsigned char aStorage[0x28];
    };

    Storage_14006E5A0(const Handler_1412FC6C0& t) { new (aStorage) FunctionImpl_1412FD5C0(t); }
    FunctionImplBase* Get() { return bHeap ? (FunctionImplBase*)(nTagged & ~1ull) : (FunctionImplBase*)this; }
    ~Storage_14006E5A0()
    {
        FunctionImplBase* pCallable = Get();
        if (pCallable)
        {
            pCallable->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_141318A20;
struct View_141318A20
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};
int sub_0000000141318A20(Object_141318A20* pThis, const View_141318A20& tPattern, Storage_14006E5A0* pCallback);   // 0x0000000141318A20
inline int Register(Object_141318A20* pThis, const String_1400357E0& tPattern, Storage_14006E5A0&& tCallback)
{
    return sub_0000000141318A20(pThis, (const View_141318A20&)tPattern, &tCallback);
}

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

struct Node_1412FC6C0
{
    Node_1412FC6C0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int tValue;                          // 0x10
};

inline unsigned long long Hash_1412FC6C0(unsigned long long n)
{
    const unsigned long long nHigh = n >> 33;
    n ^= nHigh;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}

// A chained hash map with 64-bit keys.
struct Map_1412FC6C0
{
    unsigned long long nBuckets;            // 0x00
    Node_1412FC6C0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline int* Get(const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets);
        Node_1412FC6C0** ppSlot = &ppBuckets[Hash_1412FC6C0(nKey) & (nBuckets - 1)];
        Node_1412FC6C0** ppLink = ppSlot;
        for (Node_1412FC6C0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Node_1412FC6C0* pNode = *ppLink;
        if (!pNode)
        {
            pNode = (Node_1412FC6C0*)sub_0000000140B3AC60()->Allocate(sizeof(Node_1412FC6C0), 16);
            pNode->pNext = *ppSlot;
            pNode->nKey = nKey;
            pNode->tValue = 0;
            *ppSlot = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoad)
                sub_00000001400DD330((U64HashTable_1400DD330*)this, nBuckets * 2);
        }
        return &pNode->tValue;
    }
};

struct Lock_1412FC6C0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct Guard_1412FC6C0
{
    Lock_1412FC6C0* pLock;

    Guard_1412FC6C0(Lock_1412FC6C0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412FC6C0() { pLock->Unlock(); }
};

struct Object_1412FC6C0
{
    char unk0x000[0x20];
    Lock_1412FC6C0* pLock;                  // 0x020
    char unk0x028[0xA0 - 0x28];
    char aPatterns[0x308 - 0xA0];           // 0x0A0
    Map_1412FC6C0 tIds;                     // 0x300

    void sub_00000001412FC6C0(unsigned long long nId, const char* szPattern);
};

// Registers a pattern for a request, under the object's lock, and remembers the number the pattern got.
// 0x00000001412FC6C0
void Object_1412FC6C0::sub_00000001412FC6C0(unsigned long long nId, const char* szPattern)
{
    Guard_1412FC6C0 tGuard(pLock);
    if (szPattern)
    {
        Map_1412FC6C0* const pIds = &tIds;
        Object_141318A20* const pPatterns = (Object_141318A20*)aPatterns;
        const int nNumber = Register(pPatterns, String_1400357E0(szPattern), Storage_14006E5A0(Handler_1412FC6C0{ this, nId }));
        *pIds->Get(nId) = nNumber;
    }
}

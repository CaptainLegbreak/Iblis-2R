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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline void FreeText(char* pText)
{
    sub_0000000140BB4BD0()->Free(pText);
}

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140035890(const char* pText) { sub_000000014005CDA0(this, pText, *pText ? strlen(pText) : 0); }
    ~String_140035890()
    {
        if (!bNotOwned)
            FreeText(pData);
    }
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Object_14138B0F0;
struct Handle_14138C010;
struct FunctionStorage;
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// What to do with an answer: the object it is for and the request's id.
struct Handler_14138B0F0
{
    Object_14138B0F0* pObject;              // 0x00
    unsigned long long nId;                 // 0x08
};

struct FunctionImpl_14138BFF0 : FunctionImplBase   // vtable 0x0000000141802178
{
    Handler_14138B0F0 tHandler;             // 0x08

    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;                 // 0x000000014138C010
    void GetTypeInfo() override;            // 0x000000014005F2E0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014138BFF0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;         // 0x000000014138BFF0
    FunctionImpl_14138BFF0(const Handler_14138B0F0& t) : tHandler(t) {}
};

// A function object kept in place, or outside with the lowest bit of the pointer set.
struct Storage_1400781C0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
        unsigned char aStorage[0x28];
    };

    Storage_1400781C0(const Handler_14138B0F0& t) { new (aStorage) FunctionImpl_14138BFF0(t); }
    FunctionImplBase* Get() { return bHeap ? (FunctionImplBase*)(nTagged & ~1ull) : (FunctionImplBase*)this; }
    ~Storage_1400781C0()
    {
        FunctionImplBase* pCallable = Get();
        if (pCallable)
        {
            pCallable->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Object_1413A7760;
struct View_1413A7760
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};
int sub_00000001413A7760(Object_1413A7760* pThis, const View_1413A7760& tPattern, Storage_1400781C0* pCallback);   // 0x00000001413A7760
inline int Register(Object_1413A7760* pThis, const String_140035890& tPattern, Storage_1400781C0&& tCallback)
{
    return sub_00000001413A7760(pThis, (const View_1413A7760&)tPattern, &tCallback);
}

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pMap, unsigned long long nRequested);   // 0x00000001400F9220

struct Node_14138B0F0
{
    Node_14138B0F0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int tValue;                          // 0x10
};

inline unsigned long long Hash_14138B0F0(unsigned long long n)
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
struct Map_14138B0F0
{
    unsigned long long nBuckets;            // 0x00
    Node_14138B0F0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline int* Get(const unsigned long long& nKey)
    {
        if (!ppBuckets)
            sub_00000001400F9220((U64HashTable_1400F9220*)this, nBuckets);
        Node_14138B0F0** ppSlot = &ppBuckets[Hash_14138B0F0(nKey) & (nBuckets - 1)];
        Node_14138B0F0** ppLink = ppSlot;
        for (Node_14138B0F0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Node_14138B0F0* pNode = *ppLink;
        if (!pNode)
        {
            pNode = (Node_14138B0F0*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_14138B0F0), 16);
            pNode->pNext = *ppSlot;
            pNode->nKey = nKey;
            pNode->tValue = 0;
            *ppSlot = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoad)
                sub_00000001400F9220((U64HashTable_1400F9220*)this, nBuckets * 2);
        }
        return &pNode->tValue;
    }
};

struct Lock_14138B0F0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};
struct Guard_14138B0F0
{
    Lock_14138B0F0* pLock;

    Guard_14138B0F0(Lock_14138B0F0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14138B0F0() { pLock->Unlock(); }
};

struct Object_14138B0F0
{
    char unk0x000[0x20];
    Lock_14138B0F0* pLock;                  // 0x020
    char unk0x028[0xA0 - 0x28];
    char aPatterns[0x300 - 0xA0];           // 0x0A0
    Map_14138B0F0 tIds;                     // 0x300

    void sub_000000014138B0F0(unsigned long long nId, const char* szPattern);
};

// Registers a pattern for a request, under the object's lock, and remembers the number the pattern got.
// 0x000000014138B0F0
void Object_14138B0F0::sub_000000014138B0F0(unsigned long long nId, const char* szPattern)
{
    Guard_14138B0F0 tGuard(pLock);
    if (szPattern)
    {
        Map_14138B0F0* const pIds = &tIds;
        Object_1413A7760* const pPatterns = (Object_1413A7760*)aPatterns;
        const int nNumber = Register(pPatterns, String_140035890(szPattern), Storage_1400781C0(Handler_14138B0F0{ this, nId }));
        *pIds->Get(nId) = nNumber;
    }
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Looks up the value for a key built from this object's first message and the
// given message, inserting an entry first when none exists, under the object's lock.
struct CRITICAL_SECTION;
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140A02FE0(void* pMember); // 0x0000000140A02FE0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416DE3E8[];        // 0x00000001416DE3E8

struct Message_00000001410F1350
{
    const void* pVtbl;    // 0x00
    void* p08;            // 0x08
    unsigned aHasBits[1]; // 0x10
    int n14;              // 0x14
    int n18;              // 0x18
    int n1C;              // 0x1C

    Message_00000001410F1350(const Message_00000001410F1350& from)
    {
        pVtbl = g_00000001416DE3E8;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(from);
    }

    ~Message_00000001410F1350()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&p08);
        pVtbl = g_000000014167F0C8;
    }

    void MergeFrom(const Message_00000001410F1350& from); // 0x00000001410F1350
};

struct Key_000000014106EE40
{
    Message_00000001410F1350 first;  // 0x00
    Message_00000001410F1350 second; // 0x20

    Key_000000014106EE40(const Message_00000001410F1350& a, const Message_00000001410F1350& b)
        : first(a), second(b)
    {
    }
};

struct Node_000000014106EE40
{
    char aUnk00[0x48];
    void* pValue; // 0x48
};

struct Iterator_000000014106EE40
{
    Node_000000014106EE40* pNode;
    void* pBucket;
    void* pEnd;
    void* apMore[2];
};

struct IAllocator_14106EE40
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator_14106EE40
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];               // 0x000000014169B820
struct DefaultAllocator;
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
struct IAllocator;
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator_14106EE40* GetAllocator_14106EE40()
{
    if (!(*(IAllocator_14106EE40**)&g_pAllocator))
    {
        (*(DefaultAllocator_14106EE40*)&g_DefaultAllocator).pVtbl = g_000000014169B820;
        (*(IAllocator_14106EE40**)&g_pAllocator) = reinterpret_cast<IAllocator_14106EE40*>(&(*(DefaultAllocator_14106EE40*)&g_DefaultAllocator));
    }
    return (*(IAllocator_14106EE40**)&g_pAllocator);
}
inline void* operator new(unsigned long long, void* pWhere) noexcept
{
    return pWhere;
}

// The value of an entry: an empty hash table (8 buckets when it is first used, a maximum load factor of 1).
struct HashTable_14106EE40
{
    unsigned long long nBuckets; // 0x00
    void* pBuckets;              // 0x08
    unsigned long long nSize;    // 0x10
    float fMaxLoad;              // 0x18

    HashTable_14106EE40()
    {
        nBuckets = 8;
        nSize = 0;
        pBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};

struct Map_000000014106EE40
{
    Iterator_000000014106EE40 sub_00000001410B2620(const Key_000000014106EE40& key); // 0x00000001410B2620
    void*& sub_00000001410B2450(const Key_000000014106EE40& key);                    // 0x00000001410B2450

    void* FindValue(const Key_000000014106EE40& key)
    {
        Iterator_000000014106EE40 it = sub_00000001410B2620(key);
        return it.pNode ? it.pNode->pValue : nullptr;
    }
    void Insert(const Key_000000014106EE40& key)
    {
        struct { Node_000000014106EE40* v; } pFoundHeld;   // non-original: a one-member struct decides the register
    pFoundHeld.v = sub_00000001410B2620(key).pNode;
        _ReadWriteBarrier();
        if (!pFoundHeld.v)
        {
            void* pMemory = GetAllocator_14106EE40()->Allocate(sizeof(HashTable_14106EE40), 0x10);
            HashTable_14106EE40* pTableLocal = pMemory ? new (pMemory) HashTable_14106EE40() : nullptr;
            HashTable_14106EE40*& pTable = pTableLocal;
            sub_00000001410B2450(key) = pTable;
        }
    }
};

struct Lock_000000014106EE40
{
    CRITICAL_SECTION* pMutex;
    bool bOwns;
};

struct Owner_000000014106EE40
{
    char aUnk00[0x68];
    Map_000000014106EE40* pMap; // 0x68
    char cs[0x28];              // 0x70
    char aUnk98[0x08];
    Message_00000001410F1350 first; // 0xA0
};

// 0x000000014106EE40
void* sub_000000014106EE40(Owner_000000014106EE40* pOwner, const Message_00000001410F1350& second, void* pUnused, Lock_000000014106EE40* pLock)
{
    if (pLock)
    {
        CRITICAL_SECTION* pMutex = reinterpret_cast<CRITICAL_SECTION*>(pOwner->cs);
        EnterCriticalSection(pMutex);
        if (pLock->bOwns)
            LeaveCriticalSection(pLock->pMutex);
        pLock->pMutex = pMutex;
        pLock->bOwns = true;
    }

    Key_000000014106EE40 key(pOwner->first, second);
    Map_000000014106EE40* pMap = pOwner->pMap;
    void* pValue = pMap->FindValue(key);
    if (!pValue)
    {
        pMap->Insert(key);
        pValue = pOwner->pMap->FindValue(key);
    }
    return pValue;
}

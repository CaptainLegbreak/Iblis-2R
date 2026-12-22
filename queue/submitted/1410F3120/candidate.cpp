extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Looks up the value for a key built from this object's first message and the
// given message, inserting an entry first when none exists, under the object's lock.
struct CRITICAL_SECTION;
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140A7CCF0(void* pMember); // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBD98[];        // 0x00000001417CBD98

struct Message_0000000141175800
{
    const void* pVtbl;    // 0x00
    void* p08;            // 0x08
    unsigned aHasBits[1]; // 0x10
    int n14;              // 0x14
    int n18;              // 0x18
    int n1C;              // 0x1C

    Message_0000000141175800(const Message_0000000141175800& from)
    {
        pVtbl = g_00000001417CBD98;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(from);
    }

    ~Message_0000000141175800()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&p08);
        pVtbl = g_000000014176C5F0;
    }

    void MergeFrom(const Message_0000000141175800& from); // 0x0000000141175800
};

struct Key_00000001410F3120
{
    Message_0000000141175800 first;  // 0x00
    Message_0000000141175800 second; // 0x20

    Key_00000001410F3120(const Message_0000000141175800& a, const Message_0000000141175800& b)
        : first(a), second(b)
    {
    }
};

struct Node_00000001410F3120
{
    char aUnk00[0x48];
    void* pValue; // 0x48
};

struct Iterator_00000001410F3120
{
    Node_00000001410F3120* pNode;
    void* pBucket;
    void* pEnd;
    void* apMore[2];
};

struct IAllocator_1410F3120
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator_1410F3120
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];               // 0x0000000141788AB8
struct DefaultAllocator;
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
struct IAllocator;
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator_1410F3120* GetAllocator_1410F3120()
{
    if (!(*(IAllocator_1410F3120**)&g_pAllocator))
    {
        (*(DefaultAllocator_1410F3120*)&g_DefaultAllocator).pVtbl = g_0000000141788AB8;
        (*(IAllocator_1410F3120**)&g_pAllocator) = reinterpret_cast<IAllocator_1410F3120*>(&(*(DefaultAllocator_1410F3120*)&g_DefaultAllocator));
    }
    return (*(IAllocator_1410F3120**)&g_pAllocator);
}
inline void* operator new(unsigned long long, void* pWhere) noexcept
{
    return pWhere;
}

// The value of an entry: an empty hash table (8 buckets when it is first used, a maximum load factor of 1).
struct HashTable_1410F3120
{
    unsigned long long nBuckets; // 0x00
    void* pBuckets;              // 0x08
    unsigned long long nSize;    // 0x10
    float fMaxLoad;              // 0x18

    HashTable_1410F3120()
    {
        nBuckets = 8;
        nSize = 0;
        pBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};

struct Map_00000001410F3120
{
    Iterator_00000001410F3120 sub_0000000141136C60(const Key_00000001410F3120& key); // 0x0000000141136C60
    void*& sub_0000000141136A90(const Key_00000001410F3120& key);                    // 0x0000000141136A90

    void* FindValue(const Key_00000001410F3120& key)
    {
        Iterator_00000001410F3120 it = sub_0000000141136C60(key);
        return it.pNode ? it.pNode->pValue : nullptr;
    }
    void Insert(const Key_00000001410F3120& key)
    {
        struct { Node_00000001410F3120* v; } pFoundHeld;   // non-original: a one-member struct decides the register
    pFoundHeld.v = sub_0000000141136C60(key).pNode;
        _ReadWriteBarrier();
        if (!pFoundHeld.v)
        {
            void* pMemory = GetAllocator_1410F3120()->Allocate(sizeof(HashTable_1410F3120), 0x10);
            HashTable_1410F3120* pTableLocal = pMemory ? new (pMemory) HashTable_1410F3120() : nullptr;
            HashTable_1410F3120*& pTable = pTableLocal;
            sub_0000000141136A90(key) = pTable;
        }
    }
};

struct Lock_00000001410F3120
{
    CRITICAL_SECTION* pMutex;
    bool bOwns;
};

struct Owner_00000001410F3120
{
    char aUnk00[0x68];
    Map_00000001410F3120* pMap; // 0x68
    char cs[0x28];              // 0x70
    char aUnk98[0x08];
    Message_0000000141175800 first; // 0xA0
};

// 0x00000001410F3120
void* sub_00000001410F3120(Owner_00000001410F3120* pOwner, const Message_0000000141175800& second, void* pUnused, Lock_00000001410F3120* pLock)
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

    Key_00000001410F3120 key(pOwner->first, second);
    Map_00000001410F3120* pMap = pOwner->pMap;
    void* pValue = pMap->FindValue(key);
    if (!pValue)
    {
        pMap->Insert(key);
        pValue = pOwner->pMap->FindValue(key);
    }
    return pValue;
}

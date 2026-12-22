// Looks up the value for a key built from this object's first message and the
// given message, inserting an entry first when none exists, under the object's lock.
struct CRITICAL_SECTION;
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Message_0000000141175800
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    unsigned aHasBits[1];                       // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C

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

    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Message_00000001411765B0
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    unsigned aHasBits[1];                       // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    Message_00000001411765B0(const Message_00000001411765B0& from)
    {
        pVtbl = g_00000001417CBF80;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(from);
    }

    ~Message_00000001411765B0()
    {
        pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&p08);
        pVtbl = g_000000014176C5F0;
    }

    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
};

struct Key_00000001410F32E0
{
    Message_0000000141175800 first;             // 0x00
    Message_00000001411765B0 second;            // 0x20

    Key_00000001410F32E0(const Message_0000000141175800& a, const Message_00000001411765B0& b)
        : first(a), second(b)
    {
    }
};

struct Node_00000001410F32E0
{
    char aUnk00[0x50];
    void* pValue;                               // 0x50
};

struct Iterator_00000001410F32E0
{
    Node_00000001410F32E0* pNode;
    void* pBucket;
    void* pEnd;
};

struct Map_00000001410F32E0
{
    void Insert(const Key_00000001410F32E0& key);   // 0x00000001411360D0
    Iterator_00000001410F32E0 Find(const Key_00000001410F32E0& key);   // 0x00000001411368D0

    void* FindValue(const Key_00000001410F32E0& key)
    {
        Iterator_00000001410F32E0 it = Find(key);
        return it.pNode ? it.pNode->pValue : nullptr;
    }
};

struct Store_00000001410F32E0
{
    char aUnk00[0x20];
    Map_00000001410F32E0 map;                   // 0x20
};

struct Lock_00000001410F32E0
{
    CRITICAL_SECTION* pMutex;
    bool bOwns;
};

struct Owner_00000001410F32E0
{
    char aUnk00[0x68];
    Store_00000001410F32E0* pStore;             // 0x68
    char cs[0x28];                              // 0x70
    char aUnk98[0x08];
    Message_0000000141175800 first;             // 0xA0
};

// 0x00000001410F32E0
void* sub_00000001410F32E0(Owner_00000001410F32E0* pOwner, const Message_00000001411765B0& second, void* pUnused, Lock_00000001410F32E0* pLock)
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

    Key_00000001410F32E0 key(pOwner->first, second);
    Store_00000001410F32E0* pStore = pOwner->pStore;
    void* pValue = pStore->map.FindValue(key);
    if (!pValue)
    {
        pStore->map.Insert(key);
        pValue = pOwner->pStore->map.FindValue(key);
    }
    return pValue;
}

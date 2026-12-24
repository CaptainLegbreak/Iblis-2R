// Looks up the value for a key built from this object's first message and the
// given message, inserting an entry first when none exists, under the object's lock.
struct CRITICAL_SECTION;
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Message_00000001410F1350
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    unsigned aHasBits[1];                       // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C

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

    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Message_00000001410F2100
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    unsigned aHasBits[1];                       // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    Message_00000001410F2100(const Message_00000001410F2100& from)
    {
        pVtbl = g_00000001416DE220;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(from);
    }

    ~Message_00000001410F2100()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&p08);
        pVtbl = g_000000014167F0C8;
    }

    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
};

struct Key_000000014106F000
{
    Message_00000001410F1350 first;             // 0x00
    Message_00000001410F2100 second;            // 0x20

    Key_000000014106F000(const Message_00000001410F1350& a, const Message_00000001410F2100& b)
        : first(a), second(b)
    {
    }
};

struct Node_000000014106F000
{
    char aUnk00[0x50];
    void* pValue;                               // 0x50
};

struct Iterator_000000014106F000
{
    Node_000000014106F000* pNode;
    void* pBucket;
    void* pEnd;
};

struct Map_000000014106F000
{
    void Insert(const Key_000000014106F000& key);   // 0x00000001410B1A90
    Iterator_000000014106F000 Find(const Key_000000014106F000& key);   // 0x00000001410B2290

    void* FindValue(const Key_000000014106F000& key)
    {
        Iterator_000000014106F000 it = Find(key);
        return it.pNode ? it.pNode->pValue : nullptr;
    }
};

struct Store_000000014106F000
{
    char aUnk00[0x20];
    Map_000000014106F000 map;                   // 0x20
};

struct Lock_000000014106F000
{
    CRITICAL_SECTION* pMutex;
    bool bOwns;
};

struct Owner_000000014106F000
{
    char aUnk00[0x68];
    Store_000000014106F000* pStore;             // 0x68
    char cs[0x28];                              // 0x70
    char aUnk98[0x08];
    Message_00000001410F1350 first;             // 0xA0
};

// 0x000000014106F000
void* sub_000000014106F000(Owner_000000014106F000* pOwner, const Message_00000001410F2100& second, void* pUnused, Lock_000000014106F000* pLock)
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

    Key_000000014106F000 key(pOwner->first, second);
    Store_000000014106F000* pStore = pOwner->pStore;
    void* pValue = pStore->map.FindValue(key);
    if (!pValue)
    {
        pStore->map.Insert(key);
        pValue = pOwner->pStore->map.FindValue(key);
    }
    return pValue;
}

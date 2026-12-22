struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_141339440
{
    virtual void Destroy(bool bFree) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141339440
{
    unsigned long long nWord;
    unsigned long long aCapture[4];
    ~Function_141339440()
    {
        Callable_141339440* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141339440*)(nWord & ~1ull) : (Callable_141339440*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct String_141339440
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage
    char aInline[0x10];             // 0x18
    ~String_141339440()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510

struct Headers_141339440
{
    char aData[0x28];
    ~Headers_141339440() { sub_0000000140095510((Map_140095510*)this); }
};

struct Owner_141338D30
{
    char aData[0x1B8];
    ~Owner_141338D30();   // 0x0000000141338D30
};

typedef void (*FreeFunc)(void*);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

// A curl string list node.
struct Slist_141339440
{
    char* pData;
    Slist_141339440* pNext;
};

inline void FreeSlist_141339440(Slist_141339440* pList)
{
    Slist_141339440* pItem = pList;
    do
    {
        Slist_141339440* pNext = pItem->pNext;
        gpfn_0000000141997548(pItem->pData);
        pItem->pData = nullptr;
        gpfn_0000000141997548(pItem);
        pItem = pNext;
    } while (pItem);
}

struct Owner;
void sub_0000000141336CA0(Owner* self, void* key);   // 0x0000000141336CA0
struct Connection_140B88000;
void sub_0000000140B76310(Connection_140B88000* pHandle);   // 0x0000000140B76310
void sub_0000000140B85790(void* pHandle);   // 0x0000000140B85790
struct Node_140BB05E0;
void sub_0000000140BB05E0(Node_140BB05E0* pShare);   // 0x0000000140BB05E0

// An HTTP request: unregisters its handle from the owner, releases the transfer, the header list and the shared
// state, then destroys its members.
struct Request_141339440
{
    void* pUnk00;                   // 0x00
    void* pUnk08;                   // 0x08
    Owner* pOwner;                  // 0x10
    String_141339440 tUrl;          // 0x18
    Owner_141338D30 tBody;          // 0x40
    Connection_140B88000* pHandle;  // 0x1F8
    Slist_141339440* pHeaderList;   // 0x200
    Node_140BB05E0* pShare;         // 0x208
    void* pUnk210;                  // 0x210
    String_141339440 tMethod;       // 0x218
    Headers_141339440 tHeaders;     // 0x240
    Function_141339440 tOnProgress; // 0x268
    Function_141339440 tOnDone;     // 0x290

    ~Request_141339440();
};

// 0x0000000141339440
Request_141339440::~Request_141339440()
{
    sub_0000000141336CA0(pOwner, pHandle);
    sub_0000000140B76310(pHandle);
    Connection_140B88000* pLocal = pHandle;
    if (pLocal)
        sub_0000000140B85790(&pLocal);
    pHandle = nullptr;
    if (pHeaderList)
    {
        FreeSlist_141339440(pHeaderList);
        pHeaderList = nullptr;
    }
    if (pShare)
    {
        sub_0000000140BB05E0(pShare);
        pShare = nullptr;
    }
}

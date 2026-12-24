struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_1412B2990
{
    virtual void Destroy(bool bFree) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1412B2990
{
    unsigned long long nWord;
    unsigned long long aCapture[4];
    ~Function_1412B2990()
    {
        Callable_1412B2990* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1412B2990*)(nWord & ~1ull) : (Callable_1412B2990*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct String_1412B2990
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10, top bit set: inline storage
    char aInline[0x10];             // 0x18
    ~String_1412B2990()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00

struct Headers_1412B2990
{
    char aData[0x28];
    ~Headers_1412B2990() { sub_0000000140084B00((Map_140084B00*)this); }
};

struct Owner_1412B2280
{
    char aData[0x1B8];
    ~Owner_1412B2280();   // 0x00000001412B2280
};

typedef void (*FreeFunc)(void*);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

// A curl string list node.
struct Slist_1412B2990
{
    char* pData;
    Slist_1412B2990* pNext;
};

inline void FreeSlist_1412B2990(Slist_1412B2990* pList)
{
    Slist_1412B2990* pItem = pList;
    do
    {
        Slist_1412B2990* pNext = pItem->pNext;
        gpfn_00000001418A86E8(pItem->pData);
        pItem->pData = nullptr;
        gpfn_00000001418A86E8(pItem);
        pItem = pNext;
    } while (pItem);
}

struct Owner;
void sub_00000001412B01F0(Owner* self, void* key);   // 0x00000001412B01F0
struct Connection_140B0E090;
void sub_0000000140AFC3A0(Connection_140B0E090* pHandle);   // 0x0000000140AFC3A0
void sub_0000000140B0B820(void* pHandle);   // 0x0000000140B0B820
struct Node_140B36670;
void sub_0000000140B36670(Node_140B36670* pShare);   // 0x0000000140B36670

// An HTTP request: unregisters its handle from the owner, releases the transfer, the header list and the shared
// state, then destroys its members.
struct Request_1412B2990
{
    void* pUnk00;                   // 0x00
    void* pUnk08;                   // 0x08
    Owner* pOwner;                  // 0x10
    String_1412B2990 tUrl;          // 0x18
    Owner_1412B2280 tBody;          // 0x40
    Connection_140B0E090* pHandle;  // 0x1F8
    Slist_1412B2990* pHeaderList;   // 0x200
    Node_140B36670* pShare;         // 0x208
    void* pUnk210;                  // 0x210
    String_1412B2990 tMethod;       // 0x218
    Headers_1412B2990 tHeaders;     // 0x240
    Function_1412B2990 tOnProgress; // 0x268
    Function_1412B2990 tOnDone;     // 0x290

    ~Request_1412B2990();
};

// 0x00000001412B2990
Request_1412B2990::~Request_1412B2990()
{
    sub_00000001412B01F0(pOwner, pHandle);
    sub_0000000140AFC3A0(pHandle);
    Connection_140B0E090* pLocal = pHandle;
    if (pLocal)
        sub_0000000140B0B820(&pLocal);
    pHandle = nullptr;
    if (pHeaderList)
    {
        FreeSlist_1412B2990(pHeaderList);
        pHeaderList = nullptr;
    }
    if (pShare)
    {
        sub_0000000140B36670(pShare);
        pShare = nullptr;
    }
}

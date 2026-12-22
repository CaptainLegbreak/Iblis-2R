struct IAllocator_140B5FE70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);   // 0x20
};

struct Table_140B33910;
void sub_0000000140B33910(Table_140B33910* pTable);   // 0x0000000140B33910

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80
struct Members_140B5FE70;
void sub_0000000140B65CE0(Members_140B5FE70* pMembers);   // 0x0000000140B65CE0

struct Queue_140B5FE70
{
    IAllocator_140B5FE70* pAllocator;   // 0x00
    char pad08[0x70];
    void* pBuffer;                      // 0x78
    char pad80[0x4];
    int nCount;                         // 0x84
    char pad88[0xC];
    int nState;                         // 0x94
};

struct Object_140B5FE70
{
    void* p00;
    unsigned long long nAllocatorTagged;    // 0x08: allocator pointer, low bit set when it is not ours
    void* pName;                            // 0x10
    char pad18[0x58 - 0x18];
    char tMembers[0xA48 - 0x58];            // 0x58
    char tTableA48[0x30];                   // 0xA48
    Queue_140B5FE70 tQueue;                 // 0xA78
    char padB10[0x8];
    char tTableB18[0x28];                   // 0xB18
};

// Tears the object down member by member, frees its name through its allocator and gives the object back to pAllocator.
// 0x0000000140B5FE70
void sub_0000000140B5FE70(IAllocator_140B5FE70* pAllocator, Object_140B5FE70* pObject)
{
    if (!pObject)
        return;
    sub_0000000140B33910(reinterpret_cast<Table_140B33910*>(pObject->tTableB18));
    Queue_140B5FE70* pQueue = &pObject->tQueue;
    pQueue->nState = 0;
    sub_0000000140BC7C80(reinterpret_cast<sub_0000000140BC7BB0_Object*>(pQueue));
    if (pQueue->pBuffer)
    {
        pQueue->pAllocator->Free(pQueue->pBuffer);
        pQueue->pBuffer = nullptr;
    }
    pQueue->nCount = 0;
    sub_0000000140B33910(reinterpret_cast<Table_140B33910*>(pObject->tTableA48));
    sub_0000000140B65CE0(reinterpret_cast<Members_140B5FE70*>(pObject->tMembers));
    if (!(*reinterpret_cast<unsigned char*>(&pObject->nAllocatorTagged) & 1))
        reinterpret_cast<IAllocator_140B5FE70*>(pObject->nAllocatorTagged & ~1ull)->Free(pObject->pName);
    pAllocator->Free(pObject);
}

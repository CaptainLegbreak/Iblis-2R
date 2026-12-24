extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D25F00;   // 0x0000000141D25F00
extern sub_0000000140B4D810_Object g_0000000141D25FA0;   // 0x0000000141D25FA0
extern _RTL_SRWLOCK g_0000000141D25F98;   // 0x0000000141D25F98
extern _RTL_SRWLOCK g_0000000141D26038;   // 0x0000000141D26038

struct Shared_140237350
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void DeleteThis();
    int n08;
    long nRefs;                             // 0x0C
};

struct Object_140227350
{
    int nType;                              // 0x00
    char unk0x04[0x04];
    unsigned int nId;                       // 0x08
    char unk0x0C[0x04];
    void* pEntry;                           // 0x10
    char unk0x18[0x20];
    void* pBuffer;                          // 0x38
    char unk0x40[0x50];
    void* pAttachment;                      // 0x90
    char unk0x98[0x08];
    Shared_140237350* pShared;              // 0xA0
};

struct sub_000000014020D770_Obj;
void sub_000000014020D770(sub_000000014020D770_Obj* pObject);   // 0x000000014020D770
struct Unit28FCA0;
void sub_0000000140248C90(Unit28FCA0* pObject);   // 0x0000000140248C90
struct Inventory;
void sub_000000014023DFE0(Inventory* pAttachment);   // 0x000000014023DFE0

// Retires the object: runs its two teardown steps, takes a type-1 object's entry off its list, marks it type 6 with
// no id, drops its shared reference, releases the attachment and puts the object on the free list.
// 0x0000000140237350
void sub_0000000140237350(Object_140227350* pObject)
{ Object_140227350*& l_pObject = pObject;
    if (!l_pObject)
        return;
    sub_000000014020D770((sub_000000014020D770_Obj*)l_pObject);
    sub_0000000140248C90((Unit28FCA0*)l_pObject);
    if (l_pObject->nType == 1)
    {
        void* pEntry = l_pObject->pEntry;
        AcquireSRWLockExclusive(&g_0000000141D26038);
        sub_0000000140B4DDE0(&g_0000000141D25FA0, static_cast<char*>(pEntry));
        ReleaseSRWLockExclusive(&g_0000000141D26038);
    }
    l_pObject->nType = 6;
    l_pObject->nId = 0xFFFFFFFFu;
    Shared_140237350* pShared = l_pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->DeleteThis();
    if (l_pObject->pAttachment)
        sub_000000014023DFE0((Inventory*)l_pObject->pAttachment);
    AcquireSRWLockExclusive(&g_0000000141D25F98);
    sub_0000000140B4DDE0(&g_0000000141D25F00, reinterpret_cast<char*>(l_pObject));
    ReleaseSRWLockExclusive(&g_0000000141D25F98);
}

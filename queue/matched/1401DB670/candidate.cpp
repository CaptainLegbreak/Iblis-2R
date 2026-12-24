// Scalar deleting destructor: sets the vtable, frees the three owned buffers (a negative capacity marks storage
// that is not owned), destroys the bucket table, clears two flags, runs the base destructor (0x140198230), then
// frees the object when asked (sized when flag 4 is set).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class Heap_1401B3BF0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141636288[];   // 0x0000000141636288

struct Buffer_1401DB670
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    char aUnk18[0x10];

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

void sub_0000000140198230(void* pObject);   // 0x0000000140198230
// iblis: differs called with the derived object, which the base destructor takes as its own type
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct Object_1401DB670
{
    void** pVtbl;                           // 0x000
    char aBase[0x5E0 - 0x8];
    bool bFirst;                            // 0x5E0
    char a5E1[0xF];
    bool bSecond;                           // 0x5F0
    char a5F1[0x7];
    D2BucketTable tTable;                   // 0x5F8
    char a608[0x640 - 0x608];
    Buffer_1401DB670 tFirst;                // 0x640
    char a668[0x698 - 0x668];
    Buffer_1401DB670 tSecond;               // 0x698
    char a6C0[0x6D0 - 0x6C0];
    Buffer_1401DB670 tThird;                // 0x6D0
};

// 0x00000001401DB670
void* sub_00000001401DB670(Object_1401DB670* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141636288;
    pThis->tThird.Release();
    pThis->tSecond.Release();
    pThis->tFirst.Release();
    Member_14006EFD0(&pThis->tTable);
    pThis->bSecond = false;
    pThis->bFirst = false;
    sub_0000000140198230(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401B3BF0*)((char*)&g_0000000141998D18))->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x700);
    }
    return pThis;
}

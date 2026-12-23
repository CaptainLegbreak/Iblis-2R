// Scalar deleting destructor: sets the vtable, frees the three owned buffers (a negative capacity marks storage
// that is not owned), destroys the bucket table, clears two flags, runs the base destructor (0x1401DACA0), then
// frees the object when asked (sized when flag 4 is set).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class Heap_1401F6750
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_00000001417224A0[];   // 0x00000001417224A0

struct Buffer_14021EDC0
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
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

void sub_00000001401DACA0(void* pObject);   // 0x00000001401DACA0
// iblis: differs called with the derived object, which the base destructor takes as its own type
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct Object_14021EDC0
{
    void** pVtbl;                           // 0x000
    char aBase[0x5E0 - 0x8];
    bool bFirst;                            // 0x5E0
    char a5E1[0xF];
    bool bSecond;                           // 0x5F0
    char a5F1[0x7];
    D2BucketTable tTable;                   // 0x5F8
    char a608[0x640 - 0x608];
    Buffer_14021EDC0 tFirst;                // 0x640
    char a668[0x698 - 0x668];
    Buffer_14021EDC0 tSecond;               // 0x698
    char a6C0[0x6D0 - 0x6C0];
    Buffer_14021EDC0 tThird;                // 0x6D0
};

// 0x000000014021EDC0
void* sub_000000014021EDC0(Object_14021EDC0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417224A0;
    pThis->tThird.Release();
    pThis->tSecond.Release();
    pThis->tFirst.Release();
    Member_140079D20(&pThis->tTable);
    pThis->bSecond = false;
    pThis->bFirst = false;
    sub_00000001401DACA0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401F6750*)((char*)&g_0000000141A87F18))->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x700);
    }
    return pThis;
}

// 0x00000001401DACA0: destructor body: sets this class's vtable, destroys the member at 0x5A8, frees the two owned
// buffers at 0x580 and 0x558 (a negative capacity marks storage that is not owned), then runs the base destructor.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1401DACA0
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

extern void* g_0000000141720238[];   // 0x0000000141720238
void sub_0000000140663DD0(void* pMember);   // 0x0000000140663DD0
// iblis: differs the member destructor takes only the member; the four-argument declarations came from a forwarder that passes its registers through
struct Base_140688160
{
    ~Base_140688160();   // 0x00000001406736F0
};

struct Object_1401DACA0
{
    void** pVtbl;                           // 0x000
    char aBase[0x558 - 0x8];
    Buffer_1401DACA0 tFirst;                // 0x558
    Buffer_1401DACA0 tSecond;               // 0x580
    char tMember[0x10];                     // 0x5A8
};

// 0x00000001401DACA0
void sub_00000001401DACA0(Object_1401DACA0* pThis)
{
    pThis->pVtbl = g_0000000141720238;
    sub_0000000140663DD0(pThis->tMember);
    pThis->tSecond.Release();
    pThis->tFirst.Release();
    reinterpret_cast<Base_140688160*>(pThis)->~Base_140688160();
}

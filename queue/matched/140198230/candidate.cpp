// 0x0000000140198230: destructor body: sets this class's vtable, destroys the member at 0x5A8, frees the two owned
// buffers at 0x580 and 0x558 (a negative capacity marks storage that is not owned), then runs the base destructor.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140198230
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

extern void* g_0000000141633FE8[];   // 0x0000000141633FE8
void sub_00000001405F4490(void* pMember);   // 0x00000001405F4490
// iblis: differs the member destructor takes only the member; the four-argument declarations came from a forwarder that passes its registers through
struct Base_140618770
{
    ~Base_140618770();   // 0x0000000140603E40
};

struct Object_140198230
{
    void** pVtbl;                           // 0x000
    char aBase[0x558 - 0x8];
    Buffer_140198230 tFirst;                // 0x558
    Buffer_140198230 tSecond;               // 0x580
    char tMember[0x10];                     // 0x5A8
};

// 0x0000000140198230
void sub_0000000140198230(Object_140198230* pThis)
{
    pThis->pVtbl = g_0000000141633FE8;
    sub_00000001405F4490(pThis->tMember);
    pThis->tSecond.Release();
    pThis->tFirst.Release();
    reinterpret_cast<Base_140618770*>(pThis)->~Base_140618770();
}

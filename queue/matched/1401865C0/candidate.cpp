struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_00000001416338B0[];   // 0x00000001416338B0
extern void* g_0000000141633910[];   // 0x0000000141633910

struct Buffer_1401865C0
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_1401865C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1401865C0
{
    void** volatile pVtbl;
    char aUnk08[0x108 - 0x08];
    Buffer_1401865C0 tBuffer;               // 0x108
    char aUnk120[0x130 - 0x120];
    char tMember[0x8];                      // 0x130
};

struct Object_00000001405F7690;
struct Object_00000001405F7690
{
    ~Object_00000001405F7690();   // 0x00000001405F7690
};
void sub_00000001405F4490(char* pThis);   // 0x00000001405F4490
// iblis: differs this caller passes only the object; the other declarations list registers the destructor never reads

// Destructor: destroys the member at +0x130 and the buffer at +0x108, then runs the base destructor.
// 0x00000001401865C0
void sub_00000001401865C0(void* pObject)
{
    Object_1401865C0* pThis = (Object_1401865C0*)pObject;
    pThis->pVtbl = g_00000001416338B0;
    sub_00000001405F4490(pThis->tMember);
    pThis->tBuffer.~Buffer_1401865C0();
    pThis->pVtbl = g_0000000141633910;
    ((Object_00000001405F7690*)pThis)->~Object_00000001405F7690();
}

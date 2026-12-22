struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_000000014171FB28[];   // 0x000000014171FB28
extern void* g_000000014171FB88[];   // 0x000000014171FB88

struct Buffer_1401C89E0
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_1401C89E0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1401C89E0
{
    void** volatile pVtbl;
    char aUnk08[0x108 - 0x08];
    Buffer_1401C89E0 tBuffer;               // 0x108
    char aUnk120[0x130 - 0x120];
    char tMember[0x8];                      // 0x130
};

struct Object_0000000140666FD0;
struct Object_0000000140666FD0
{
    ~Object_0000000140666FD0();   // 0x0000000140666FD0
};
void sub_0000000140663DD0(char* pThis);   // 0x0000000140663DD0
// iblis: differs this caller passes only the object; the other declarations list registers the destructor never reads

// Destructor: destroys the member at +0x130 and the buffer at +0x108, then runs the base destructor.
// 0x00000001401C89E0
void sub_00000001401C89E0(void* pObject)
{
    Object_1401C89E0* pThis = (Object_1401C89E0*)pObject;
    pThis->pVtbl = g_000000014171FB28;
    sub_0000000140663DD0(pThis->tMember);
    pThis->tBuffer.~Buffer_1401C89E0();
    pThis->pVtbl = g_000000014171FB88;
    ((Object_0000000140666FD0*)pThis)->~Object_0000000140666FD0();
}

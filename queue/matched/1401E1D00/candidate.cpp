struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141636428[];   // 0x0000000141636428
struct sub_0000000140186690_Obj;
void sub_0000000140186690(sub_0000000140186690_Obj* pThis);   // 0x0000000140186690
void sub_0000000140237350(void* pHeld);   // 0x0000000140237350
// iblis: differs the same parameters, under the types this unit uses
struct Object_140198230;
void sub_0000000140198230(Object_140198230*);   // 0x0000000140198230
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct Buffer_1401E1D00
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative when the storage is not owned

    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1401E1D00
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x5D8 - 0x8];
    Buffer_1401E1D00 tBuffer;               // 0x5D8
    char unk0x5F0[0x5F8 - 0x5F0];
    char unk0x5F8[0x600 - 0x5F8];
    void* pHeld;                            // 0x600
    char unk0x610[0x618 - 0x608];
    char aMember[1];                        // 0x618
};

// Scalar deleting destructor: releases the held pointer, destroys the member at 0x618, frees the
// buffer, runs the base destructor, then frees the object when bit 0 is set (sized delete when bit 2 is set).
// 0x00000001401E1D00
Object_1401E1D00* sub_00000001401E1D00(Object_1401E1D00* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141636428;
    if (pThis->pHeld)
        sub_0000000140237350(pThis->pHeld);
    sub_0000000140186690((sub_0000000140186690_Obj*)pThis->aMember);
    pThis->tBuffer.Free();
    sub_0000000140198230((Object_140198230*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator_415AEB00*)((char*)&g_0000000141998D18))->Free(pThis);
            return pThis;
        }
        sub_0000000140063C80(pThis, 0x848);
    }
    return pThis;
}

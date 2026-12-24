// iblis: std:c++17
// Destructor of a class over Object_1409C0640: drops two index entries, runs the shared teardown, releases six interfaces, frees two owned arrays, destroys two queues, then runs the base destructor.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001409A4740(char* pIndex, void* pKey);   // 0x00000001409A4740
// iblis: differs LTCG dropped the last two arguments at this call site (no r8/r9 setup in the original)

struct Object_1409C4E20;
void sub_00000001409C4E20(Object_1409C4E20* pThis);   // 0x00000001409C4E20
struct Queue_1409AE330;
void sub_00000001409AE330(Queue_1409AE330* pThis);   // 0x00000001409AE330
struct Object_1409C0640;
void sub_00000001409C0640(Object_1409C4E20* pObject);   // 0x00000001409C0640

extern const char g_0000000141678E38[];   // 0x0000000141678E38
extern const char g_0000000141678E40[];   // 0x0000000141678E40

struct Releasable_1409BE6A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Array_1409BE6A0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};

struct Object_1409BE6A0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x20 - 0x08];
    const void* pSecondVtbl;                // 0x020
    char unk0x028[0x68 - 0x28];
    Releasable_1409BE6A0* apParts[6];       // 0x068
    char tQueue98[0x20];                    // 0x098
    char tQueueB8[0x20];                    // 0x0B8
    char unk0x0D8[0xF0 - 0xD8];
    char* pIndexF0;                         // 0x0F0
    char unk0x0F8[0x118 - 0xF8];
    Array_1409BE6A0 tArray118;              // 0x118
    char unk0x130[0x138 - 0x130];
    void* pKey138;                          // 0x138
    char unk0x140[0x168 - 0x140];
    char* pIndex168;                        // 0x168
    char unk0x170[0x190 - 0x170];
    Array_1409BE6A0 tArray190;              // 0x190
    char unk0x1A8[0x1B0 - 0x1A8];
    void* pKey1B0;                          // 0x1B0
};

inline void ReleasePart_1409BE6A0(Releasable_1409BE6A0*& pPart)
{
    if (pPart)
    {
        pPart->Release();
        pPart = nullptr;
    }
}

inline void FreeArray_1409BE6A0(Array_1409BE6A0& tArray)
{
    if (tArray.nCapacity >= 0)
    {
        void* pData = tArray.pData;
        sub_0000000140B3AC60()->Free(pData);
        tArray.pData = nullptr;
    }
}

// 0x00000001409BE6A0
void sub_00000001409BE6A0(Object_1409BE6A0* pThis)
{
    pThis->pVtbl = g_0000000141678E38;
    pThis->pSecondVtbl = g_0000000141678E40;
    _ReadWriteBarrier();   // the vtable stores of a real destructor come before any member read
    sub_00000001409A4740(pThis->pIndexF0, pThis->pKey138);
    sub_00000001409A4740(pThis->pIndex168, pThis->pKey1B0);
    sub_00000001409C4E20((Object_1409C4E20*)pThis);
    ReleasePart_1409BE6A0(pThis->apParts[0]);
    ReleasePart_1409BE6A0(pThis->apParts[1]);
    ReleasePart_1409BE6A0(pThis->apParts[2]);
    ReleasePart_1409BE6A0(pThis->apParts[3]);
    ReleasePart_1409BE6A0(pThis->apParts[4]);
    ReleasePart_1409BE6A0(pThis->apParts[5]);
    FreeArray_1409BE6A0(pThis->tArray190);
    FreeArray_1409BE6A0(pThis->tArray118);
    sub_00000001409AE330((Queue_1409AE330*)pThis->tQueueB8);
    sub_00000001409AE330((Queue_1409AE330*)pThis->tQueue98);
    sub_00000001409C0640((Object_1409C4E20*)((Object_1409C0640*)pThis));
}

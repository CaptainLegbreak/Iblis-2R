struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DCA58

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Array_1410F96A0;
void sub_00000001410F96A0(Array_1410F96A0* pArray);   // 0x00000001410F96A0
struct Array_14110C160;
void sub_000000014110C160(Array_14110C160* pArray);   // 0x000000014110C160
struct Array_1411275E0;
void sub_00000001411275E0(Array_1411275E0* pArray);   // 0x00000001411275E0

struct sub_0000000141238C00
{
    char aData[0x50];
    ~sub_0000000141238C00();   // 0x0000000141238C00
};

struct Owned_0000000140C18100
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message_0000000140C18100
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140C18100* pOwned;         // 0x18
};
extern Message_0000000140C18100* g_0000000141E0F9B8;   // 0x0000000141E0F9B8
// iblis: differs the default instance of this message, compared with the object being destroyed
extern const char g_00000001417CE390[];   // 0x00000001417CE390
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417BFE80[];   // 0x00000001417BFE80
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct OwnedString_141125CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative when the storage is not owned
    char aInline[0x10];                     // 0x18
};

struct Object_141125CF0
{
    const void* pVtbl;                      // 0x000
    char aPad008[0x08];
    Message_0000000140C18100 tMessage;      // 0x010
    char aPad030[0x08];
    OwnedString_141125CF0 tFirst;           // 0x038
    OwnedString_141125CF0 tSecond;          // 0x060
    OwnedString_141125CF0 tThird;           // 0x088
    char aEntries[0x18];                    // 0x0B0
    char aFirstList[0x18];                  // 0x0C8
    char aSecondList[0x18];                 // 0x0E0
    char aItems[0x18];                      // 0x0F8
    char aFirstPointers[0x18];              // 0x110
    char aSecondPointers[0x20];             // 0x128
    sub_0000000141238C00 tState;            // 0x148
    CRITICAL_SECTION tLock;                 // 0x198
};

// Destructor: deletes the lock, destroys the protobuf state, the pointer arrays and element arrays, frees the three
// owned strings, destroys the embedded message unless it is the default instance, and leaves the base vtable.
// 0x0000000141125CF0
void sub_0000000141125CF0(Object_141125CF0* pThis)
{
    pThis->pVtbl = g_00000001417BFE80;
    DeleteCriticalSection(&pThis->tLock);
    pThis->tState.~sub_0000000141238C00();
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(pThis->aSecondPointers));
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(pThis->aFirstPointers));
    sub_00000001410F96A0(reinterpret_cast<Array_1410F96A0*>(pThis->aItems));
    sub_000000014110C160(reinterpret_cast<Array_14110C160*>(pThis->aSecondList));
    sub_000000014110C160(reinterpret_cast<Array_14110C160*>(pThis->aFirstList));
    sub_00000001411275E0(reinterpret_cast<Array_1411275E0*>(pThis->aEntries));
    if (pThis->tThird.nCapacity >= 0)
    {
        char* pData = pThis->tThird.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (pThis->tSecond.nCapacity >= 0)
    {
        char* pData = pThis->tSecond.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (pThis->tFirst.nCapacity >= 0)
    {
        char* pData = pThis->tFirst.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    Message_0000000140C18100* pMessage = &pThis->tMessage;
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pMessage != g_0000000141E0F9B8)
    {
        pMessage->pVtbl = g_00000001417CE390;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = g_00000001417CE390;
    sub_0000000140A7CCF0(&pMessage->aMembers[0x0]);
    pMessage->pVtbl = g_000000014176C5F0;
    pThis->pVtbl = g_00000001417320E0;
}

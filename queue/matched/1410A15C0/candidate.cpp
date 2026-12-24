struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154EA40

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Array_141075300;
void sub_0000000141075300(Array_141075300* pArray);   // 0x0000000141075300
struct Array_141087DA0;
void sub_0000000141087DA0(Array_141087DA0* pArray);   // 0x0000000141087DA0
struct Array_1410A2EB0;
void sub_00000001410A2EB0(Array_1410A2EB0* pArray);   // 0x00000001410A2EB0

struct sub_00000001411B4390
{
    char aData[0x50];
    ~sub_00000001411B4390();   // 0x00000001411B4390
};

struct Owned_0000000140B9D430
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message: vtable, metadata and has-bits, and an owned submessage.
struct Message
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140B9D430* pOwned;         // 0x18
};
extern Message* ChannelId_default_instance_;   // 0x0000000141D207F0
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_00000001416D28A0[];   // 0x00000001416D28A0
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct OwnedString_1410A15C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative when the storage is not owned
    char aInline[0x10];                     // 0x18
};

struct Object_1410A15C0
{
    const void* pVtbl;                      // 0x000
    char aPad008[0x08];
    Message tMessage;      // 0x010
    char aPad030[0x08];
    OwnedString_1410A15C0 tFirst;           // 0x038
    OwnedString_1410A15C0 tSecond;          // 0x060
    OwnedString_1410A15C0 tThird;           // 0x088
    char aEntries[0x18];                    // 0x0B0
    char aFirstList[0x18];                  // 0x0C8
    char aSecondList[0x18];                 // 0x0E0
    char aItems[0x18];                      // 0x0F8
    char aFirstPointers[0x18];              // 0x110
    char aSecondPointers[0x20];             // 0x128
    sub_00000001411B4390 tState;            // 0x148
    CRITICAL_SECTION tLock;                 // 0x198
};

// Destructor: deletes the lock, destroys the protobuf state, the pointer arrays and element arrays, frees the three
// owned strings, destroys the embedded message unless it is the default instance, and leaves the base vtable.
// 0x00000001410A15C0
void sub_00000001410A15C0(Object_1410A15C0* pThis)
{
    pThis->pVtbl = g_00000001416D28A0;
    DeleteCriticalSection(&pThis->tLock);
    pThis->tState.~sub_00000001411B4390();
    sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(pThis->aSecondPointers));
    sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(pThis->aFirstPointers));
    sub_0000000141075300(reinterpret_cast<Array_141075300*>(pThis->aItems));
    sub_0000000141087DA0(reinterpret_cast<Array_141087DA0*>(pThis->aSecondList));
    sub_0000000141087DA0(reinterpret_cast<Array_141087DA0*>(pThis->aFirstList));
    sub_00000001410A2EB0(reinterpret_cast<Array_1410A2EB0*>(pThis->aEntries));
    if (pThis->tThird.nCapacity >= 0)
    {
        char* pData = pThis->tThird.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->tSecond.nCapacity >= 0)
    {
        char* pData = pThis->tSecond.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->tFirst.nCapacity >= 0)
    {
        char* pData = pThis->tFirst.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    Message* pMessage = &pThis->tMessage;
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pMessage != ChannelId_default_instance_)
    {
        pMessage->pVtbl = (const char*)g_00000001416E0F88;
        if (pMessage->pOwned)
            pMessage->pOwned->DeletingDestructor(1);
    }
    else
        pMessage->pVtbl = (const char*)g_00000001416E0F88;
    sub_0000000140A02FE0(&pMessage->aMembers[0x0]);
    pMessage->pVtbl = g_000000014167F0C8;
    pThis->pVtbl = g_0000000141645A60;
}

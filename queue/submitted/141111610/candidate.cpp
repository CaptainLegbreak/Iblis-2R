struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417BF820[];   // 0x00000001417BF820
extern const char g_00000001417BFE40[];   // 0x00000001417BFE40
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Array_1410F41A0;
struct Array_1410F4430;
struct Array_140069CC0;
struct Object_1411117C0;
struct Map_140900760;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
void sub_0000000140069CC0(Array_140069CC0* pArray);   // 0x0000000140069CC0
void sub_0000000141118D60(void** ppObject);   // 0x0000000141118D60
void sub_00000001411117C0(Object_1411117C0* pThis);   // 0x00000001411117C0
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);

// A map behind its own lock.
struct LockedMap_141111610
{
    char aMap[0x20];                        // 0x00
    char aLock[0x30];                       // 0x20
};
struct Object_141111610
{
    const void* pVtbl;                      // 0x000
    char unk0x08[8];
    char aArray[0x20];                      // 0x010
    LockedMap_141111610 aMaps[7];           // 0x030
    char aLastMap[0x20];                    // 0x260
    char aLastLock[0x28];                   // 0x280
    const void* pMessageVtbl;               // 0x2A8
    char aMetadata[0x18];                   // 0x2B0
    char aHandlers[0xC8];                   // 0x2C8
    void* pObject390[2];                    // 0x390
    char aArray3A0[0x20];                   // 0x3A0
    char aArray3C0[0x18];                   // 0x3C0
    char aArray3D8[0x18];                   // 0x3D8
};

// Scalar deleting destructor: destroys the members from the last to the first, then the base's array, and frees the object when bit 0 of the flags is set.
// 0x0000000141111610
Object_141111610* sub_0000000141111610(Object_141111610* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BF820;
    sub_0000000140069CC0((Array_140069CC0*)pObject->aArray3D8);
    sub_0000000140069CC0((Array_140069CC0*)pObject->aArray3C0);
    sub_00000001410F4430((Array_1410F4430*)pObject->aArray3A0);
    sub_0000000141118D60(pObject->pObject390);
    sub_00000001411117C0((Object_1411117C0*)pObject->aHandlers);
    pObject->pMessageVtbl = g_00000001417CBD98;
    sub_0000000140A7CCF0(pObject->aMetadata);
    pObject->pMessageVtbl = g_000000014176C5F0;
    DeleteCriticalSection(pObject->aLastLock);
    sub_0000000140900760((Map_140900760*)pObject->aLastMap);
    DeleteCriticalSection(pObject->aMaps[6].aLock);
    sub_0000000140900760((Map_140900760*)pObject->aMaps[6].aMap);
    DeleteCriticalSection(pObject->aMaps[5].aLock);
    sub_0000000140900760((Map_140900760*)pObject->aMaps[5].aMap);
    DeleteCriticalSection(pObject->aMaps[4].aLock);
    sub_0000000140900760((Map_140900760*)pObject->aMaps[4].aMap);
    DeleteCriticalSection(pObject->aMaps[3].aLock);
    sub_0000000140900760((Map_140900760*)pObject->aMaps[3].aMap);
    DeleteCriticalSection(pObject->aMaps[2].aLock);
    sub_0000000140900760((Map_140900760*)pObject->aMaps[2].aMap);
    DeleteCriticalSection(pObject->aMaps[1].aLock);
    sub_0000000140900760((Map_140900760*)pObject->aMaps[1].aMap);
    DeleteCriticalSection(pObject->aMaps[0].aLock);
    sub_0000000140900760((Map_140900760*)pObject->aMaps[0].aMap);
    pObject->pVtbl = g_00000001417BFE40;
    sub_00000001410F41A0((Array_1410F41A0*)pObject->aArray);
    sub_00000001410F4430((Array_1410F4430*)pObject->aArray);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}

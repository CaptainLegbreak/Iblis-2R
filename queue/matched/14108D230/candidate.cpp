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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416D23F0[];   // 0x00000001416D23F0
extern const char g_00000001416D2860[];   // 0x00000001416D2860
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Array_14106FEC0;
struct Array_141070150;
struct Array_140064770;
struct Object_14108D3E0;
struct Map_14088F1C0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
void sub_0000000140064770(Array_140064770* pArray);   // 0x0000000140064770
void sub_0000000141094570(void** ppObject);   // 0x0000000141094570
void sub_000000014108D3E0(Object_14108D3E0* pThis);   // 0x000000014108D3E0
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);

// A map behind its own lock.
struct LockedMap_14108D230
{
    char aMap[0x20];                        // 0x00
    char aLock[0x30];                       // 0x20
};
struct Object_14108D230
{
    const void* pVtbl;                      // 0x000
    char unk0x08[8];
    char aArray[0x20];                      // 0x010
    LockedMap_14108D230 aMaps[7];           // 0x030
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
// 0x000000014108D230
Object_14108D230* sub_000000014108D230(Object_14108D230* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416D23F0;
    sub_0000000140064770((Array_140064770*)pObject->aArray3D8);
    sub_0000000140064770((Array_140064770*)pObject->aArray3C0);
    sub_0000000141070150((Array_141070150*)pObject->aArray3A0);
    sub_0000000141094570(pObject->pObject390);
    sub_000000014108D3E0((Object_14108D3E0*)pObject->aHandlers);
    pObject->pMessageVtbl = g_00000001416DE3E8;
    sub_0000000140A02FE0(pObject->aMetadata);
    pObject->pMessageVtbl = g_000000014167F0C8;
    DeleteCriticalSection(pObject->aLastLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aLastMap);
    DeleteCriticalSection(pObject->aMaps[6].aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aMaps[6].aMap);
    DeleteCriticalSection(pObject->aMaps[5].aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aMaps[5].aMap);
    DeleteCriticalSection(pObject->aMaps[4].aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aMaps[4].aMap);
    DeleteCriticalSection(pObject->aMaps[3].aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aMaps[3].aMap);
    DeleteCriticalSection(pObject->aMaps[2].aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aMaps[2].aMap);
    DeleteCriticalSection(pObject->aMaps[1].aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aMaps[1].aMap);
    DeleteCriticalSection(pObject->aMaps[0].aLock);
    sub_000000014088F1C0((Map_14088F1C0*)pObject->aMaps[0].aMap);
    pObject->pVtbl = g_00000001416D2860;
    sub_000000014106FEC0((Array_14106FEC0*)pObject->aArray);
    sub_0000000141070150((Array_141070150*)pObject->aArray);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}

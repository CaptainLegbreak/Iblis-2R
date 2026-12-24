struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern char g_0000000141C1C460[];   // 0x0000000141C1C460
extern const char g_00000001416744C8[];   // 0x00000001416744C8
struct Owner_0000000140951EE0;
struct Context_0000000140951EE0;
void sub_0000000140951EE0(Owner_0000000140951EE0* pOwner, Context_0000000140951EE0* pContext);   // 0x0000000140951EE0

struct sub_00000001400E8170_Buffer
{
    char aData[0x18];
};
void sub_00000001400E8170(sub_00000001400E8170_Buffer* pBuffer);   // 0x00000001400E8170

// A list of registered resources.
struct List_14094EA10
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    char pad10[0x38 - 0x10];

    __forceinline ~List_14094EA10() { sub_00000001400E8170((sub_00000001400E8170_Buffer*)this); }
};

struct Resources_14094EA10
{
    void* aTables[3];                       // 0x00
    void* aPayloads[3];                     // 0x18
    List_14094EA10 aLists[3];               // 0x30
    void* aObjects[3];                      // 0xD8
};
void sub_000000014094EA10(Resources_14094EA10* pResources);   // 0x000000014094EA10

struct Object_1409568A0;
struct Object_1409568A0
{
    ~Object_1409568A0();   // 0x00000001409577F0
};

// The common part of the render passes; its destructor is 0x1409577F0.
struct Pass_140950EC0
{
    const void* pVtbl;                      // 0x000
    char pad008[0x1C0 - 0x08];

    __forceinline ~Pass_140950EC0() { ((Object_1409568A0*)this)->~Object_1409568A0(); }
};

static __forceinline void ReleaseResource(void*& pResource)
{
    if (pResource)
    {
        sub_00000001409A3300(&g_0000000141C1D818, 11, pResource);
        pResource = nullptr;
    }
}

struct Object_140950EC0 : Pass_140950EC0
{
    List_14094EA10 aLists[3];               // 0x1C0
    void* aFirst[3];                        // 0x268
    void* aSecond[3];                       // 0x280
    Resources_14094EA10 tResources298;      // 0x298
    Resources_14094EA10 tResources388;      // 0x388

    ~Object_140950EC0();
};

// Releases the resources, then destroys the lists and the base.
// 0x0000000140950EC0
Object_140950EC0::~Object_140950EC0()
{
    pVtbl = g_00000001416744C8;
    sub_000000014094EA10(&tResources298);
    sub_000000014094EA10(&tResources388);
    for (int i = 0; i < 3; ++i)
    {
        ReleaseResource(aFirst[i]);
        ReleaseResource(aSecond[i]);
    }
    sub_0000000140951EE0((Owner_0000000140951EE0*)this, (Context_0000000140951EE0*)g_0000000141C1C460);
}

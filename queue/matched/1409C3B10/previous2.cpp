struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
extern char g_0000000141D0B630[];   // 0x0000000141D0B630
extern const char g_00000001417616F0[];   // 0x00000001417616F0
struct Owner_00000001409C4B30;
struct Context_00000001409C4B30;
void sub_00000001409C4B30(Owner_00000001409C4B30* pOwner, Context_00000001409C4B30* pContext);   // 0x00000001409C4B30

struct sub_0000000140104820_Buffer
{
    char aData[0x18];
};
void sub_0000000140104820(sub_0000000140104820_Buffer* pBuffer);   // 0x0000000140104820

// A list of registered resources.
struct List_1409C1660
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    char pad10[0x38 - 0x10];

    __forceinline ~List_1409C1660() { sub_0000000140104820((sub_0000000140104820_Buffer*)this); }
};

struct Resources_1409C1660
{
    void* aTables[3];                       // 0x00
    void* aPayloads[3];                     // 0x18
    List_1409C1660 aLists[3];               // 0x30
    void* aObjects[3];                      // 0xD8
};
void sub_00000001409C1660(Resources_1409C1660* pResources);   // 0x00000001409C1660

struct Object_1409C94B0;
struct Object_1409C94B0
{
    ~Object_1409C94B0();   // 0x00000001409CA400
};

// The common part of the render passes; its destructor is 0x1409CA400.
struct Pass_1409C3B10
{
    const void* pVtbl;                      // 0x000
    char pad008[0x1C0 - 0x08];

    __forceinline ~Pass_1409C3B10() { ((Object_1409C94B0*)this)->~Object_1409C94B0(); }
};

static __forceinline void ReleaseResource(void*& pResource)
{
    if (pResource)
    {
        sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 11, pResource);
        pResource = nullptr;
    }
}

struct Object_1409C3B10 : Pass_1409C3B10
{
    List_1409C1660 aLists[3];               // 0x1C0
    void* aFirst[3];                        // 0x268
    void* aSecond[3];                       // 0x280
    Resources_1409C1660 tResources298;      // 0x298
    Resources_1409C1660 tResources388;      // 0x388

    ~Object_1409C3B10();
};

// Releases the resources, then destroys the lists and the base.
// 0x00000001409C3B10
Object_1409C3B10::~Object_1409C3B10()
{
    pVtbl = g_00000001417616F0;
    sub_00000001409C1660(&tResources298);
    sub_00000001409C1660(&tResources388);
    for (int i = 0; i < 3; ++i)
    {
        ReleaseResource(aFirst[i]);
        ReleaseResource(aSecond[i]);
    }
    sub_00000001409C4B30((Owner_00000001409C4B30*)this, (Context_00000001409C4B30*)g_0000000141D0B630);
}

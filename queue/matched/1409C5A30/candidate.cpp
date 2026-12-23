struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
extern const char g_00000001417617E0[];   // 0x00000001417617E0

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
struct Pass_1409C5A30
{
    const void* pVtbl;                      // 0x000
    char pad008[0x1C0 - 0x08];

    __forceinline ~Pass_1409C5A30() { ((Object_1409C94B0*)this)->~Object_1409C94B0(); }
};

static __forceinline void ReleaseResource(void*& pResource)
{
    if (pResource)
    {
        sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 11, pResource);
        pResource = nullptr;
    }
}

struct Object_1409C5A30 : Pass_1409C5A30
{
    void* aResources[3];                    // 0x1C0
    List_1409C1660 aLists[3];               // 0x1D8
    Resources_1409C1660 tResources;         // 0x280

    ~Object_1409C5A30();
};

// Releases the resources, the listed ones too, then destroys the lists and the base.
// 0x00000001409C5A30
Object_1409C5A30::~Object_1409C5A30()
{
    pVtbl = g_00000001417617E0;
    sub_00000001409C1660(&tResources);
    for (int i = 0; i < 3; ++i)
    {
        ReleaseResource(aResources[i]);
        List_1409C1660* pList = &aLists[i];
        void** p = pList->pData;
        void** pEnd = p + pList->nCount;
        for (; p != pEnd; ++p)
        {
            if (*p)
                sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 11, *p);
        }
        pList->nCount = 0;
    }
}

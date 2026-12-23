// iblis: std:c++17
// Hands every element of an entity's component to the handler, then drops the component's handle under the lock.
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Handle_140761AE0
{
    int nIndex;                             // 0x0
    unsigned short nGeneration;             // 0x4
    unsigned short nTable;                  // 0x6
};
struct Element_140621770
{
    unsigned long long a[2];
};
struct Component_140621770
{
    Handle_140761AE0 hHandle;                       // 0x00
    Element_140621770* pData;               // 0x08
    unsigned long long nCount;              // 0x10
    char _pad18[0x30 - 0x18];

    Element_140621770* begin() { return pData; }
    Element_140621770* end() { return pData + nCount; }
};
struct Pool_1405905B0
{
    void* pVtbl;                            // 0x00
    unsigned int** ppPages;                 // 0x08
    char _pad10[0x38 - 0x10];
    Component_140621770* pComponents;       // 0x38

    Component_140621770& Get(unsigned int nEntity)
    {
        return pComponents[ppPages[(nEntity >> 8) & 0xFFF][static_cast<unsigned char>(nEntity)]];
    }
};
struct Registry_1405905B0
{
    Pool_1405905B0& Assure();   // 0x00000001405905B0
};
struct Registry_1406156B0
{
    void sub_0000000140617940(Element_140621770& tElement, Handle_140761AE0 hHandle);   // 0x0000000140617940
};
Registry_1406156B0* sub_00000001406156B0();   // 0x00000001406156B0
struct Manager_140615710;
Manager_140615710* sub_0000000140615710();   // 0x0000000140615710
void sub_00000001415B5D90();   // 0x00000001415B5D90
struct Initializer_140621770
{
    Initializer_140621770()
    {
        sub_0000000140615710();
        atexit(sub_00000001415B5D90);
    }
};
bool sub_0000000140761AE0(Handle_140761AE0 tHandle);   // 0x0000000140761AE0
void sub_000000014076CBA0(Handle_140761AE0 tHandle);   // 0x000000014076CBA0
extern _RTL_SRWLOCK g_0000000141F98698;   // 0x0000000141F98698
extern const Handle_140761AE0 g_00000001416556A8;   // 0x00000001416556A8

// 0x0000000140621770
void sub_0000000140621770(Registry_1405905B0* pRegistry, unsigned int nEntity)
{
    Component_140621770& tComponent = pRegistry->Assure().Get(nEntity);
    for (Element_140621770& tElement : tComponent)
        sub_00000001406156B0()->sub_0000000140617940(tElement, tComponent.hHandle);
    static Initializer_140621770 s_tInit;
    if (sub_0000000140761AE0(tComponent.hHandle))
    {
        AcquireSRWLockExclusive(&g_0000000141F98698);
        sub_000000014076CBA0(tComponent.hHandle);
        tComponent.hHandle = g_00000001416556A8;
        ReleaseSRWLockExclusive(&g_0000000141F98698);
    }
}

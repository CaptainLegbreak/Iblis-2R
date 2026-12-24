// iblis: std:c++17
// Hands every element of an entity's component to the handler, then drops the component's handle under the lock.
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Handle_1406F1DE0
{
    int nIndex;                             // 0x0
    unsigned short nGeneration;             // 0x4
    unsigned short nTable;                  // 0x6
};
struct Element_1405B1E20
{
    unsigned long long a[2];
};
struct Component_1405B1E20
{
    Handle_1406F1DE0 hHandle;                       // 0x00
    Element_1405B1E20* pData;               // 0x08
    unsigned long long nCount;              // 0x10
    char _pad18[0x30 - 0x18];

    Element_1405B1E20* begin() { return pData; }
    Element_1405B1E20* end() { return pData + nCount; }
};
struct Pool_140521BE0
{
    void* pVtbl;                            // 0x00
    unsigned int** ppPages;                 // 0x08
    char _pad10[0x38 - 0x10];
    Component_1405B1E20* pComponents;       // 0x38

    Component_1405B1E20& Get(unsigned int nEntity)
    {
        return pComponents[ppPages[(nEntity >> 8) & 0xFFF][static_cast<unsigned char>(nEntity)]];
    }
};
struct Registry_140521BE0
{
    Pool_140521BE0& Assure();   // 0x0000000140521BE0
};
struct Registry_1405A66C0
{
    void sub_00000001405A8950(Element_1405B1E20& tElement, Handle_1406F1DE0 hHandle);   // 0x00000001405A8950
};
Registry_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0
struct Manager_1405A6720;
Manager_1405A6720* sub_00000001405A6720();   // 0x00000001405A6720
void sub_0000000141527610();   // 0x0000000141527610
struct Initializer_1405B1E20
{
    Initializer_1405B1E20()
    {
        sub_00000001405A6720();
        atexit(sub_0000000141527610);
    }
};
bool sub_00000001406F1DE0(Handle_1406F1DE0 tHandle);   // 0x00000001406F1DE0
void sub_00000001406FCEA0(Handle_1406F1DE0 tHandle);   // 0x00000001406FCEA0
extern _RTL_SRWLOCK g_0000000141EA9288;   // 0x0000000141EA9288
extern const Handle_1406F1DE0 g_00000001415757D8;   // 0x00000001415757D8

// 0x00000001405B1E20
void sub_00000001405B1E20(Registry_140521BE0* pRegistry, unsigned int nEntity)
{
    Component_1405B1E20& tComponent = pRegistry->Assure().Get(nEntity);
    for (Element_1405B1E20& tElement : tComponent)
        sub_00000001405A66C0()->sub_00000001405A8950(tElement, tComponent.hHandle);
    static Initializer_1405B1E20 s_tInit;
    if (sub_00000001406F1DE0(tComponent.hHandle))
    {
        AcquireSRWLockExclusive(&g_0000000141EA9288);
        sub_00000001406FCEA0(tComponent.hHandle);
        tComponent.hHandle = g_00000001415757D8;
        ReleaseSRWLockExclusive(&g_0000000141EA9288);
    }
}

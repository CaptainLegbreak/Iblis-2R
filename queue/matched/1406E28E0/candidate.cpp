struct Id_1406E28E0
{
    int nValue;                     // 0x00

    Id_1406E28E0() {}
};

Id_1406E28E0 sub_00000001406DC9B0(void* pSource);   // 0x00000001406DC9B0
struct Object_1405793A0;
Object_1405793A0* sub_00000001405793A0();   // 0x00000001405793A0
void sub_00000001405C7560();   // 0x00000001405C7560
void sub_000000014005F410();   // 0x000000014005F410

struct Binding_1406E28E0
{
    void (*pfnInvoke)();            // 0x00
    unsigned long long nStorage;    // 0x08
    void* pUnused10;                // 0x10
    void (*pfnRelease)();           // 0x18
    void* pContext;                 // 0x20
};

// Builds a binding for the source's id.
// 0x00000001406E28E0
Binding_1406E28E0* sub_00000001406E28E0(Binding_1406E28E0* pBinding, void** ppSource)
{
    const Id_1406E28E0 tId = sub_00000001406DC9B0(*ppSource);
    pBinding->nStorage = 0;
    pBinding->pfnInvoke = sub_00000001405C7560;
    *(Id_1406E28E0*)&pBinding->nStorage = tId;
    pBinding->pfnRelease = sub_000000014005F410;
    pBinding->pContext = ((void*)sub_00000001405793A0());
    return pBinding;
}

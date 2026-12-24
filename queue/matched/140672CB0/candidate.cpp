struct Id_140672CB0
{
    int nValue;                     // 0x00

    Id_140672CB0() {}
};

Id_140672CB0 sub_000000014066CD80(void* pSource);   // 0x000000014066CD80
struct Object_14050A990;
Object_14050A990* sub_000000014050A990();   // 0x000000014050A990
void sub_00000001405589B0();   // 0x00000001405589B0
void sub_0000000140063C80();   // 0x0000000140063C80

struct Binding_140672CB0
{
    void (*pfnInvoke)();            // 0x00
    unsigned long long nStorage;    // 0x08
    void* pUnused10;                // 0x10
    void (*pfnRelease)();           // 0x18
    void* pContext;                 // 0x20
};

// Builds a binding for the source's id.
// 0x0000000140672CB0
Binding_140672CB0* sub_0000000140672CB0(Binding_140672CB0* pBinding, void** ppSource)
{
    const Id_140672CB0 tId = sub_000000014066CD80(*ppSource);
    pBinding->nStorage = 0;
    pBinding->pfnInvoke = sub_00000001405589B0;
    *(Id_140672CB0*)&pBinding->nStorage = tId;
    pBinding->pfnRelease = sub_0000000140063C80;
    pBinding->pContext = ((void*)sub_000000014050A990());
    return pBinding;
}

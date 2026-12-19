struct Hash_1406DCA10
{
    unsigned int nHash;

    Hash_1406DCA10(const char* szText);   // 0x00000001406DCA10
};
struct Object_1406E7DB0;
Object_1406E7DB0* sub_00000001406E7DB0();   // 0x00000001406E7DB0
void sub_00000001406FC300();   // 0x00000001406FC300
void sub_000000014005F410();   // 0x000000014005F410

struct Binding_1406E2890
{
    void (*pfnInvoke)();            // 0x00
    unsigned long long nStorage;    // 0x08
    void* pUnused10;                // 0x10
    void (*pfnRelease)();           // 0x18
    void* pContext;                 // 0x20
};

// Builds a binding for the source's id.
// 0x00000001406E2890
Binding_1406E2890* sub_00000001406E2890(Binding_1406E2890* pBinding, const char** ppSource)
{
    const Hash_1406DCA10 tId(*ppSource);
    pBinding->nStorage = 0;
    pBinding->pfnInvoke = sub_00000001406FC300;
    *(Hash_1406DCA10*)&pBinding->nStorage = tId;
    pBinding->pfnRelease = sub_000000014005F410;
    pBinding->pContext = sub_00000001406E7DB0();
    return pBinding;
}

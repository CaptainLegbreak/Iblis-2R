struct Hash_14066CDE0
{
    unsigned int nHash;

    Hash_14066CDE0(const char* szText);   // 0x000000014066CDE0
};
struct Object_140678180;
Object_140678180* sub_0000000140678180();   // 0x0000000140678180
void sub_000000014068C6D0();   // 0x000000014068C6D0
void sub_0000000140063C80();   // 0x0000000140063C80

struct Binding_140672C60
{
    void (*pfnInvoke)();            // 0x00
    unsigned long long nStorage;    // 0x08
    void* pUnused10;                // 0x10
    void (*pfnRelease)();           // 0x18
    void* pContext;                 // 0x20
};

// Builds a binding for the source's id.
// 0x0000000140672C60
Binding_140672C60* sub_0000000140672C60(Binding_140672C60* pBinding, const char** ppSource)
{
    const Hash_14066CDE0 tId(*ppSource);
    pBinding->nStorage = 0;
    pBinding->pfnInvoke = sub_000000014068C6D0;
    *(Hash_14066CDE0*)&pBinding->nStorage = tId;
    pBinding->pfnRelease = sub_0000000140063C80;
    pBinding->pContext = sub_0000000140678180();
    return pBinding;
}

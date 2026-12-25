extern void* g_00000001416B8E50[];   // 0x00000001416b8e50
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Message_140CF1DA0
{
    void SharedDtor();   // 0x0000000140CF1DA0
};
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pThis);   // 0x0000000140A02FE0

struct Object_0000000140C19760
{
    void** volatile pVtbl;    // +0x00
    char aBase[0x40];         // +0x08
    char aMember[0x68];       // +0x48
};

// 0x0000000140C19760
void sub_0000000140C19760(Object_0000000140C19760* pFirst, Object_0000000140C19760* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->pVtbl = g_00000001416B8E50;
        ((Message_140CF1DA0*)pFirst)->SharedDtor();
        sub_00000001406B4820((Array_1406B4820*)pFirst->aMember);
        sub_0000000140A02FE0(pFirst->aBase);
        pFirst->pVtbl = (void**)g_000000014167F0C8;
    }
}

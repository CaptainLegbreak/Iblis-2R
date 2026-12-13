extern void* g_000000014174F318[];   // 0x000000014174F318
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pThis);   // 0x0000000140A7CCF0

class Child_00000001406576B0
{
public:
    virtual ~Child_00000001406576B0();
};

struct Object_00000001406576B0
{
    void** volatile pVtbl;                  // +0x00
    char aBase[0x10];                       // +0x08
    Child_00000001406576B0* pChild;         // +0x18
    char aRest[0x40 - 0x20];                // +0x20
};
extern void* g_0000000141DDCE30;   // 0x0000000141DDCE30

// Destroys a range of 0x40-byte messages: each deletes its child unless it is the default instance.
// The vtable store sits in both branches because the original tests for the default instance before the store.
// 0x00000001406576B0
void sub_00000001406576B0(Object_00000001406576B0* pFirst, Object_00000001406576B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst != g_0000000141DDCE30)
        {
            pFirst->pVtbl = g_000000014174F318;
            delete pFirst->pChild;
        }
        else
            pFirst->pVtbl = g_000000014174F318;
        sub_0000000140A7CCF0(pFirst->aBase);
        pFirst->pVtbl = (void**)g_000000014176C5F0;
    }
}

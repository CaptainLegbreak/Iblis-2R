extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
inline void Free_140FBD590(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// An object paired with the function to call on it.
struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)(void*);             // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
void sub_0000000140E90990(void (*pfnCallback)());   // 0x0000000140E90990
void sub_000000014100F4E0();   // 0x000000014100F4E0
// Points a delegate at a plain function: the shared caller gets the function as its object.
inline void Set(Delegate_140F319A0& t, void (*pfn)()) { t.pfnCallback = (void (*)(void*))sub_0000000140E90990; t.pObject = (void*)pfn; }
struct sub_000000014077ABD0_Obj;
extern sub_000000014077ABD0_Obj* g_0000000141CFAEB0;   // 0x0000000141CFAEB0

// The number that stands for no entry.
struct Index_140FBD590
{
    int nValue;                             // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
inline Index_140FBD590 NoIndex() { return *(const Index_140FBD590*)&g_0000000141C48F60; }
struct sub_00000001405ABDB0
{
    Index_140FBD590 tIndex;                 // 0x00

    sub_00000001405ABDB0();   // 0x00000001405ABDB0
};
extern sub_00000001405ABDB0 g_0000000141DCC7A0[16];   // 0x0000000141DCC7A0
extern sub_00000001405ABDB0 g_0000000141DCC8B0[16];   // 0x0000000141DCC8B0

struct Context_14100F8F0;
typedef void Sample_14100F8F0(Context_14100F8F0& tContext, const float* pRandom, float* pFirst, float* pLast);
extern void* g_0000000141E76790[128];   // 0x0000000141E76790
extern Sample_14100F8F0* g_0000000141E76B90;   // 0x0000000141E76B90
extern Sample_14100F8F0* g_0000000141E76B98;   // 0x0000000141E76B98
extern void* g_0000000141E76BA0[128];   // 0x0000000141E76BA0

struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
struct Array_000000014100A3D0;
void sub_000000014100A3D0(Array_000000014100A3D0* pArray);   // 0x000000014100A3D0

struct Table_141009D00
{
    Counted_140775010** ppItems;            // 0x00
    int nItems;                             // 0x08
    char a0C[4];
    char a10[0x10];                         // 0x10

    ~Table_141009D00()
    {
        sub_000000014100A3D0((Array_000000014100A3D0*)a10);
        if (ppItems)
        {
            sub_0000000140775010(ppItems, 0, nItems);
            if (ppItems)
            {
                Free_140FBD590(ppItems);
                ppItems = nullptr;
            }
        }
    }
};
extern Table_141009D00* g_0000000141D205D0;   // 0x0000000141D205D0

// Clears the tables of the samplers, stops listening, and throws the table of the names away.
// 0x0000000140FBD590
void sub_0000000140FBD590()
{
    memset(g_0000000141E76790, 0, sizeof(g_0000000141E76790));
    Delegate_140F319A0 tDelegate;
    Set(tDelegate, sub_000000014100F4E0);
    sub_00000001408D2A70((char*)g_0000000141CFAEB0 + 0x138, &tDelegate);
    memset(g_0000000141E76BA0, 0, sizeof(g_0000000141E76BA0));
    g_0000000141E76B98 = nullptr;
    g_0000000141E76B90 = nullptr;
    for (auto& t : g_0000000141DCC7A0)
        t.tIndex = NoIndex();
    for (auto& t : g_0000000141DCC8B0)
        t.tIndex = NoIndex();
    Table_141009D00* const pTable = g_0000000141D205D0;
    if (pTable)
    {
        pTable->~Table_141009D00();
        Free_140FBD590(pTable);
    }
    g_0000000141D205D0 = nullptr;
}

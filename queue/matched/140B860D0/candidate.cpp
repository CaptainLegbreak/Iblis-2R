// iblis: lang:c
// libcurl handle teardown: frees its strings and buffers, empties its link list and frees the handle.
#define NULL ((void*)0)
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

typedef struct Strings_140B8B640 Strings_140B8B640;
struct Strings_140B8B640
{
    void* p00;
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
};
void sub_0000000140B8B640(Strings_140B8B640* pThis);   // 0x0000000140B8B640

typedef struct Link_140B937E0 Link_140B937E0;
struct Link_140B937E0
{
    void* pOwner;                               // 0x00
    Link_140B937E0* pPrev;                      // 0x08
    Link_140B937E0* pNext;                      // 0x10
};

typedef struct List_140B937E0 List_140B937E0;
struct List_140B937E0
{
    Link_140B937E0* pHead;                      // 0x00
    Link_140B937E0* pTail;                      // 0x08
    void (*pfnRemoved)(void* pContext, void* pOwner);   // 0x10
    unsigned long long nCount;                  // 0x18
};
void sub_0000000140B937E0(List_140B937E0* pList, Link_140B937E0* pLink, void* pContext);   // 0x0000000140B937E0

typedef struct Owner_140B86050 Owner_140B86050;
void sub_0000000140B86050(Owner_140B86050* pThis);   // 0x0000000140B86050

typedef struct Dynbuf_140B860D0
{
    char* bufr;                             // 0x00
    unsigned long long leng;                // 0x08
    unsigned long long allc;                // 0x10
    unsigned long long toobig;              // 0x18
} Dynbuf_140B860D0;

static __inline void Curl_dyn_free_140B860D0(Dynbuf_140B860D0* s)
{
    gpfn_0000000141997548(s->bufr);
    s->bufr = NULL;
    s->leng = s->allc = 0;
}

typedef struct Object_140B860D0 Object_140B860D0;
struct Object_140B860D0
{
    char aUnknown000[0x98];                 // 0x000
    void* p098;                             // 0x098
    char aUnknown0A0[0x18];                 // 0x0A0
    void* p0B8;                             // 0x0B8
    void* p0C0;                             // 0x0C0
    void* p0C8;                             // 0x0C8
    char aUnknown0D0[0x18];                 // 0x0D0
    void* p0E8;                             // 0x0E8
    char aUnknown0F0[0x20];                 // 0x0F0
    void* p110;                             // 0x110
    void* p118;                             // 0x118
    void* p120;                             // 0x120
    char aUnknown128[0x20];                 // 0x128
    void* p148;                             // 0x148
    void* p150;                             // 0x150
    char aUnknown158[0x40];                 // 0x158
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    char aUnknown1B8[0x120];                // 0x1B8
    void* p2D8;                             // 0x2D8
    Strings_140B8B640 tStringsA;            // 0x2E0
    char aUnknown338[0x8];                  // 0x338
    Strings_140B8B640 tStringsB;            // 0x340
    char aUnknown398[0xE0];                 // 0x398
    List_140B937E0 tList;                   // 0x478
    char aUnknown498[0x218];                // 0x498
    Dynbuf_140B860D0 tBuffer;               // 0x6B0
    char aUnknown6D0[0xF0];                 // 0x6D0
    void* p7C0;                             // 0x7C0
    char aUnknown7C8[0x8];                  // 0x7C8
    void* p7D0;                             // 0x7D0
    void* p7D8;                             // 0x7D8
};

// 0x0000000140B860D0
void sub_0000000140B860D0(Object_140B860D0* pThis)
{
    gpfn_0000000141997548(pThis->p148);
    pThis->p148 = NULL;
    gpfn_0000000141997548(pThis->p110);
    pThis->p110 = NULL;
    gpfn_0000000141997548(pThis->p150);
    pThis->p150 = NULL;
    gpfn_0000000141997548(pThis->p118);
    pThis->p118 = NULL;
    gpfn_0000000141997548(pThis->p120);
    pThis->p120 = NULL;
    gpfn_0000000141997548(pThis->p0E8);
    pThis->p0E8 = NULL;
    sub_0000000140B8B640(&pThis->tStringsB);
    gpfn_0000000141997548(pThis->p198);
    pThis->p198 = NULL;
    gpfn_0000000141997548(pThis->p1A0);
    pThis->p1A0 = NULL;
    gpfn_0000000141997548(pThis->p1B0);
    pThis->p1B0 = NULL;
    gpfn_0000000141997548(pThis->p1A8);
    pThis->p1A8 = NULL;
    Curl_dyn_free_140B860D0(&pThis->tBuffer);
    gpfn_0000000141997548(pThis->p098);
    pThis->p098 = NULL;
    gpfn_0000000141997548(pThis->p0C8);
    pThis->p0C8 = NULL;
    gpfn_0000000141997548(pThis->p0B8);
    pThis->p0B8 = NULL;
    gpfn_0000000141997548(pThis->p0C0);
    pThis->p0C0 = NULL;
    gpfn_0000000141997548(pThis->p7C0);
    pThis->p7C0 = NULL;
    sub_0000000140B86050((Owner_140B86050*)pThis);
    List_140B937E0* pList = &pThis->tList;
    if (pList)
    {
        while (pList->nCount > 0)
            sub_0000000140B937E0(pList, pList->pTail, NULL);
    }
    gpfn_0000000141997548(pThis->p7D8);
    pThis->p7D8 = NULL;
    sub_0000000140B8B640(&pThis->tStringsA);
    gpfn_0000000141997548(pThis->p7D0);
    pThis->p7D0 = NULL;
    gpfn_0000000141997548(pThis->p2D8);
    pThis->p2D8 = NULL;
    gpfn_0000000141997548(pThis);
}

struct Pool_140DA7E90;
void* sub_0000000140DA7E90(Pool_140DA7E90* pPool);   // 0x0000000140DA7E90
extern Pool_140DA7E90 g_0000000141C374F0;   // 0x0000000141C374F0

struct Object_140D86B10
{
    void* p00;                              // 0x00
    Object_140D86B10* pSelf08;              // 0x08
    Object_140D86B10* pSelf10;              // 0x10
    void* p18;                              // 0x18
    Object_140D86B10* pSelf20;              // 0x20
    Object_140D86B10* pSelf28;              // 0x28
    void* p30;                              // 0x30
    char pad38[0x80 - 0x38];
    int n80;                                // 0x80
    float fFirst;                           // 0x84
    void* p88;                              // 0x88
    float f90;                              // 0x90
    float fSecond;                          // 0x94
    int n98;                                // 0x98
    int n9C;                                // 0x9C
    int nA0;                                // 0xA0
    float fA4;                              // 0xA4
    long long nA8;                          // 0xA8
    unsigned short nB0;                     // 0xB0
    unsigned short nB2;                     // 0xB2
    int nB4;                                // 0xB4
    int nB8;                                // 0xB8
    unsigned short nBC;                     // 0xBC
    unsigned short nBE;                     // 0xBE
    char padC0[0xE0 - 0xC0];
    Object_140D86B10* pNext;                // 0xE0
    Object_140D86B10* pPrev;                // 0xE8
};

extern Object_140D86B10 g_0000000142531CB0;   // 0x0000000142531CB0

// The list of live objects: its head links to itself until the first insert.
inline Object_140D86B10* Head_140D86B10()
{
    if (!g_0000000142531CB0.pNext)
    {
        g_0000000142531CB0.pPrev = &g_0000000142531CB0;
        g_0000000142531CB0.pNext = &g_0000000142531CB0;
    }
    return &g_0000000142531CB0;
}

// Creates an object from the pool with the two values and links it at the front of the live list.
// 0x0000000140D86B10
Object_140D86B10* sub_0000000140D86B10(float fFirst, float fSecond)
{
    Object_140D86B10* p = (Object_140D86B10*)sub_0000000140DA7E90(&g_0000000141C374F0);
    if (p)
    {
        p->p00 = nullptr;
        p->pSelf08 = p;
        p->pSelf10 = p;
        p->p18 = nullptr;
        p->pSelf20 = p;
        p->pSelf28 = p;
        p->p30 = nullptr;
        p->n80 = 1;
        p->fFirst = fFirst;
        p->p88 = nullptr;
        p->f90 = 1.0f;
        p->fSecond = fSecond;
        p->n98 = 0;
        p->n9C = 1;
        p->nA0 = 0;
        p->fA4 = 1.0f;
        p->pNext = Head_140D86B10()->pNext;
        p->pPrev = Head_140D86B10();
        p->pNext->pPrev = p;
        p->pPrev->pNext = p;
        p->nB4 = 0;
        p->nB8 = 0;
        p->nA8 = 0;
        p->nB0 = 0;
        p->nB2 = 0xFFFF;
        p->nBC = 0xFFFF;
        p->nBE = 0;
    }
    return p;
}

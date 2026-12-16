struct Elem_14099FE20
{
    unsigned char aData[0x150];
};

typedef void (*FreeFn_14099FE20)(void* pAlloc, void* pPtr);

extern void** g_0000000141D0CEA0;                // 0x0000000141D0CEA0
extern Elem_14099FE20* g_0000000141E527A8;       // 0x0000000141E527A8
// iblis: differs typed as Elem_14099FE20* for pointer arithmetic
extern unsigned long long g_0000000141E527B0;    // 0x0000000141E527B0
extern long long g_0000000141E527B8;             // 0x0000000141E527B8

Elem_14099FE20* sub_000000014099FF30(void* pThis, unsigned long long nNewCap);   // 0x000000014099FF30
void sub_000000014099FFA0(Elem_14099FE20* pBegin, Elem_14099FE20* pEnd, Elem_14099FE20* pDst);   // 0x000000014099FFA0

// 0x000000014099FE20
void sub_000000014099FE20(void* pThis, unsigned long long nNewCap)
{
    if (nNewCap > (unsigned long long)(g_0000000141E527B8 & 0x7FFFFFFFFFFFFFFFLL))
    {
        Elem_14099FE20* pNew = sub_000000014099FF30(pThis, nNewCap);
        sub_000000014099FFA0(
            g_0000000141E527A8,
            g_0000000141E527A8 + g_0000000141E527B0,
            pNew);
        if (g_0000000141E527B8 >= 0)
        {
            Elem_14099FE20* pOld = g_0000000141E527A8;
            if (pOld)
            {
                ((FreeFn_14099FE20)g_0000000141D0CEA0[4])(&g_0000000141D0CEA0, pOld);
            }
        }
        g_0000000141E527A8 = pNew;
        g_0000000141E527B8 &= 0x7FFFFFFFFFFFFFFFLL;
    }
}

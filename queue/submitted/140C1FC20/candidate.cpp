// The Debug build's source for this function (Iblis-2R-Debug 0x143E95360) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_143E95360;
struct Object_143E95360
{
    char _unk0x00[0x8];
    unsigned char n08;                  // 0x08
    char _unk0x09[0x3];
    int n0C;                            // 0x0C
    int n10;                            // 0x10
    int n14;                            // 0x14
    int n18;                            // 0x18
    char n1C;                           // 0x1C
    char n1D;                           // 0x1D
    char n1E;                           // 0x1E
    char _unk0x1F[0x1];
    char n20;                           // 0x20
    char n21;                           // 0x21
    char n22;                           // 0x22
    char _unk0x23[0xD];
    void* p30;                          // 0x30
    char _unk0x38[0x24];
    int n5C;                            // 0x5C
};

extern char g_00000001489A4EFE[];
extern int g_0000000141C2D40C;   // 0x0000000141C2D40C
int sub_00000001414E6E40(char const*, char const*);   // 0x00000001414E6E40
static __forceinline int Call_sub_00000001414E6E40(void* a0, void* a1) { return (int)sub_00000001414E6E40((char const*)a0, (char const*)a1); }
int sub_000000014005FAE0(void*, void*, void*, ...);   // 0x000000014005FAE0
// iblis: differs the debug build's source gives it this prototype
#define _wassert(...) ((void)0)

// 0x0000000140C1FC20
int D2CMPSpriteBuildPath(Object_143E95360* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    (char)((unsigned char*)pArg4)[0] || (_wassert(L"pszShortFileName[0] != '\\0'", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2CMP\\src\\SpriteCache.cpp", 380), 0);
    if (!(char)((unsigned char*)pArg4)[0])
    {
        ((unsigned char*)pArg2)[0] = 0;
        return 0;
    }
    switch (pArg1->n0C)
    {
    case 4:
        pArg1->p30 || (_wassert(L"ptCelContext->tUnitInfo.pszFileName", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2CMP\\src\\SpriteCache.cpp", 391), 0);
        if (!pArg1->p30)
        {
            ((unsigned char*)pArg2)[0] = 0;
            return 0;
        }
        if (pArg1->n14 == 4)
        {
            if (pArg1->n08 & 1)
            {
                sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\items\\%s.dc6", (void*)"data\\global", pArg4);
            }
            else
            {
                sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\items\\%s.dc6", (void*)"data\\global", pArg4);
            }
        }
        else
        {
            if (pArg1->n14 == 3)
            {
                sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\items\\%s.dc6", (void*)"data\\global", pArg4);
            }
            else
            {
                ((unsigned char*)pArg2)[0] = 0;
                return 0;
            }
        }
        break;
    case 3:
        pArg1->p30 || (_wassert(L"ptCelContext->tUnitInfo.pszFileName", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2CMP\\src\\SpriteCache.cpp", 423), 0);
        if (!pArg1->p30)
        {
            ((unsigned char*)pArg2)[0] = 0;
            return 0;
        }
        if (g_0000000141C2D40C)
        {
            sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\%s.dcc", (void*)"data\\global\\missiles", pArg1->p30);
            pArg1->n5C |= 1;
        }
        else
        {
            sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\%s.dc6", (void*)"data\\global\\missiles", pArg1->p30);
        }
        break;
    case 6:
        if (pArg1->n08 & 2)
        {
            switch (pArg1->n18)
            {
            case 122:
                sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\%s.dc6", (void*)"data\\global\\overlays", pArg4);
                break;
            default:
                if (g_0000000141C2D40C)
                {
                    sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\%s.dcc", (void*)"data\\global\\overlays", pArg4);
                    pArg1->n5C |= 1;
                    break;
                }
                sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\%s.dc6", (void*)"data\\global\\overlays", pArg4);
            }
        }
        else
        {
            ((unsigned char*)pArg2)[0] = 0;
            return 0;
        }
        break;
    default:
    {
        void* pLocal1 = g_00000001489A4EFE;
        int nLocal2 = g_0000000141C2D40C;
        if (nLocal2 && !Call_sub_00000001414E6E40(pArg4, (void*)"OYTRlitTNhth"))
        {
            nLocal2 = 0;
            pArg1->n5C &= 0xFFFFFFFE;
        }
        switch (pArg1->n0C)
        {
        case 0:
        {
            pLocal1 = (void*)"data\\global\\CHARS";
            break;
        }
        case 1:
        {
            pLocal1 = (void*)"data\\global\\monsters";
            switch (pArg1->n10)
            {
            case 243:
            case 284:
            case 333:
            case 544:
            case 559:
            case 570:
            case 705:
            case 709:
            {
                switch (pArg1->n14)
                {
                case 0:
                {
                    nLocal2 = 0;
                }
                }
                break;
            }
            case 242:
            case 251:
            case 367:
            case 521:
            case 704:
            {
                nLocal2 = 0;
            }
            }
            break;
        }
        case 2:
        {
            switch (pArg1->n10)
            {
            case 342:
            case 563:
            {
                nLocal2 = 0;
            }
            }
            pLocal1 = (void*)"data\\global\\objects";
            break;
        }
        default:
            ((unsigned char*)pArg2)[0] = 0;
            return 0;
        }
            int nLocal3;
        if (pArg1->n1C != 32)
        {
            nLocal3 = pArg1->n1C;
        }
        else
        {
            nLocal3 = 0;
        }
            unsigned char aLocal4[4];
        aLocal4[0] = *(unsigned char*)((char*)&nLocal3 + 0);
            int nLocal5;
        if (pArg1->n1D != 32)
        {
            nLocal5 = pArg1->n1D;
        }
        else
        {
            nLocal5 = 0;
        }
        aLocal4[1] = *(unsigned char*)((char*)&nLocal5 + 0);
            int nLocal6;
        if (pArg1->n1E != 32)
        {
            nLocal6 = pArg1->n1E;
        }
        else
        {
            nLocal6 = 0;
        }
        aLocal4[2] = *(unsigned char*)((char*)&nLocal6 + 0);
        aLocal4[3] = 0;
            int nLocal7;
        if (pArg1->n20 != 32)
        {
            nLocal7 = pArg1->n20;
        }
        else
        {
            nLocal7 = 0;
        }
            unsigned char aLocal8[4];
        aLocal8[0] = *(unsigned char*)((char*)&nLocal7 + 0);
            int nLocal9;
        if (pArg1->n21 != 32)
        {
            nLocal9 = pArg1->n21;
        }
        else
        {
            nLocal9 = 0;
        }
        aLocal8[1] = *(unsigned char*)((char*)&nLocal9 + 0);
            int nLocal10;
        if (pArg1->n22 != 32)
        {
            nLocal10 = pArg1->n22;
        }
        else
        {
            nLocal10 = 0;
        }
        aLocal8[2] = *(unsigned char*)((char*)&nLocal10 + 0);
        aLocal8[3] = 0;
        if (nLocal2)
        {
            sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\%s\\%s\\%s.dcc", pLocal1, aLocal4, aLocal8, pArg4);
            pArg1->n5C |= 1;
            break;
        }
        sub_000000014005FAE0(pArg2, pArg3, (void*)"%s\\%s\\%s\\%s.dc6", pLocal1, aLocal4, aLocal8, pArg4);
    }
    }
    return 1;
}

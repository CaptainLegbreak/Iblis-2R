// The Debug build's source for this function (Iblis-2R-Debug 0x1437F05A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_1437F00A0;
struct Object_1437F00A0_2;
struct huffman_140B5CB40;
struct state_140B5C970;
struct Object_1437F05A0;
struct Object_1437F05A0_1;
struct Object_1437F05A0_2;
struct Object_1437F05A0
{
    char _unk0x00[0x130];
    void* p130;                         // 0x130
    void* p138;                         // 0x138
    unsigned int n140;                  // 0x140
    int n144;                           // 0x144
    unsigned char a148[1];
};
struct Object_1437F05A0_1
{
    unsigned char n00;                  // 0x00
};
struct Object_1437F05A0_2
{
    unsigned char n00;                  // 0x00
};

extern char g_00000001415C6560[];   // 0x00000001415C6560
extern char g_00000001415C10AC[];   // 0x00000001415C10AC
extern char g_00000001415B17A4[];   // 0x00000001415B17A4
extern char g_00000001415C65C8[];   // 0x00000001415C65C8
extern int g_0000000141C2D3EC;   // 0x0000000141C2D3EC
extern char g_0000000141C2D8C8[];   // 0x0000000141C2D8C8
extern char g_0000000141C2D8D8[];   // 0x0000000141C2D8D8
extern char g_0000000141C2D8B8[];   // 0x0000000141C2D8B8
int sub_0000000140B5CA20(Object_1437F00A0*, Object_1437F00A0_2*);   // 0x0000000140B5CA20
int construct(huffman_140B5CB40*, unsigned char const*, int);   // 0x0000000140B5CB40
int bits(state_140B5C970*, int);   // 0x0000000140B5C970

// 0x0000000140B5CCE0
int sub_0000000140B5CCE0(Object_1437F05A0* pArg1)
{
    if (g_0000000141C2D3EC)
    {
        construct((huffman_140B5CB40*)g_0000000141C2D8C8, (unsigned char const*)g_00000001415C6560, 98);
        construct((huffman_140B5CB40*)g_0000000141C2D8D8, (unsigned char const*)g_00000001415C10AC, 6);
        construct((huffman_140B5CB40*)g_0000000141C2D8B8, (unsigned char const*)g_00000001415B17A4, 7);
        g_0000000141C2D3EC = 0;
    }
    int nLocal1 = bits((state_140B5C970*)pArg1, 8);
    if (nLocal1 > 1)
    {
        return -1;
    }
    int nLocal2 = bits((state_140B5C970*)pArg1, 8);
    if (nLocal2 < 4 || nLocal2 > 6)
    {
        return -2;
    }
    do
    {
        int nLocal3;
        if (bits((state_140B5C970*)pArg1, 1))
        {
            nLocal3 = sub_0000000140B5CA20((Object_1437F00A0*)pArg1, (Object_1437F00A0_2*)g_0000000141C2D8D8);
            int nLocal4 = (short)((unsigned short*)g_00000001415C65C8)[nLocal3] + bits((state_140B5C970*)pArg1, (char)((unsigned char*)((void*)""))[nLocal3]);
            if (nLocal4 == 519)
            {
                break;
            }
            nLocal3 = nLocal4 == 2 ? 2 : nLocal2;
            unsigned int nLocal5 = sub_0000000140B5CA20((Object_1437F00A0*)pArg1, (Object_1437F00A0_2*)g_0000000141C2D8B8) << nLocal3;
            nLocal5 += bits((state_140B5C970*)pArg1, nLocal3);
            ++nLocal5;
            if (pArg1->n144 && nLocal5 > pArg1->n140)
            {
                return -3;
            }
            do
            {
                unsigned long long nLocal6 = (unsigned long long)((char*)pArg1 + pArg1->n140 + 328);
                unsigned long long nLocal7 = nLocal6 - (unsigned long long)nLocal5;
                int nLocal8 = 0x1000;
                if (pArg1->n140 < nLocal5)
                {
                    nLocal7 += (long long)nLocal8;
                    nLocal8 = nLocal5;
                }
                nLocal8 -= pArg1->n140;
                if (nLocal8 > nLocal4)
                {
                    nLocal8 = nLocal4;
                }
                nLocal4 -= nLocal8;
                pArg1->n140 += nLocal8;
                do
                {
                    ((Object_1437F05A0_1*)nLocal6)->n00 = ((Object_1437F05A0_2*)nLocal7)->n00;
                    ++nLocal6;
                    ++nLocal7;
                    --nLocal8;
                } while (nLocal8);
                if (pArg1->n140 == 0x1000)
                {
                    if (((int (*)(void*, void*, int))pArg1->p130)(pArg1->p138, pArg1->a148, pArg1->n140))
                    {
                        return 1;
                    }
                    pArg1->n140 = 0;
                    pArg1->n144 = 0;
                }
            } while (nLocal4);
            continue;
        }
        nLocal3 = nLocal1 ? sub_0000000140B5CA20((Object_1437F00A0*)pArg1, (Object_1437F00A0_2*)g_0000000141C2D8C8) : bits((state_140B5C970*)pArg1, 8);
        pArg1->a148[pArg1->n140] = *(unsigned char*)((char*)&nLocal3 + 0);
        ++pArg1->n140;
        if (pArg1->n140 == 0x1000)
        {
            if (((int (*)(void*, void*, int))pArg1->p130)(pArg1->p138, pArg1->a148, pArg1->n140))
            {
                return 1;
            }
            pArg1->n140 = 0;
            pArg1->n144 = 0;
        }
    } while (true);
    return 0;
}

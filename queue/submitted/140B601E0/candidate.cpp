// The Debug build's source for this function (Iblis-2R-Debug 0x1437F39C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct DeflateState_140B5EFB0;
struct Object_1437F6F90;
struct Object_1437F39C0;
struct Object_1437F39C0_1;
struct Object_1437F39C0
{
    Object_1437F39C0_1* p00;            // 0x00
    char _unk0x08[0x3C];
    unsigned int n44;                   // 0x44
    char _unk0x48[0x4];
    int n4C;                            // 0x4C
    void* p50;                          // 0x50
    unsigned int n58;                   // 0x58
    char _unk0x5C[0x4];
    void* p60;                          // 0x60
    void* p68;                          // 0x68
    unsigned int n70;                   // 0x70
    char _unk0x74[0x8];
    int n7C;                            // 0x7C
    int n80;                            // 0x80
    int n84;                            // 0x84
    char _unk0x88[0xC];
    unsigned int n94;                   // 0x94
    int n98;                            // 0x98
    unsigned int n9C;                   // 0x9C
    char _unk0xA0[0x166C];
    int n170C;                          // 0x170C
    char _unk0x1710[0x8];
    unsigned int n1718;                 // 0x1718
};
struct Object_1437F39C0_1
{
    char _unk0x00[0x8];
    int n08;                            // 0x08
};

int sub_0000000140B5FF60(Object_1437F6F90*, void*, unsigned int);   // 0x0000000140B5FF60
void sub_0000000140B5EFB0(DeflateState_140B5EFB0*);   // 0x0000000140B5EFB0
extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" void* memset(void*, int, unsigned long long);

// 0x0000000140B601E0
void sub_0000000140B601E0(Object_1437F39C0* pArg1)
{
    unsigned int nLocal1 = pArg1->n44;
    do
    {
        unsigned int nLocal2 = pArg1->n58 - pArg1->n9C - pArg1->n94;
        if (false)
        {
            if (!nLocal2 && !pArg1->n94 && !pArg1->n9C)
            {
                nLocal2 = nLocal1;
            }
            else
            {
                if (nLocal2 == -1)
                {
                    --nLocal2;
                }
            }
        }
        if (pArg1->n94 >= nLocal1 + pArg1->n44 - 262)
        {
            memcpy(pArg1->p50, (char*)pArg1->p50 + nLocal1, (unsigned long long)(nLocal1 - nLocal2));
            pArg1->n98 -= nLocal1;
            pArg1->n94 -= nLocal1;
            pArg1->n84 -= nLocal1;
            sub_0000000140B5EFB0((DeflateState_140B5EFB0*)pArg1);
            nLocal2 += nLocal1;
        }
        if (!pArg1->p00->n08)
        {
            break;
        }
        int nLocal3 = sub_0000000140B5FF60((Object_1437F6F90*)pArg1->p00, (char*)(&((char*)pArg1->p50)[pArg1->n94]) + pArg1->n9C, nLocal2);
        pArg1->n9C += nLocal3;
        if (pArg1->n9C + pArg1->n170C >= 3)
        {
            unsigned int nLocal4 = pArg1->n94 - pArg1->n170C;
            pArg1->n70 = ((unsigned char*)pArg1->p50)[nLocal4];
            pArg1->n70 = (pArg1->n70 << pArg1->n80 ^ ((unsigned char*)pArg1->p50)[nLocal4 + 1]) & pArg1->n7C;
            while (pArg1->n170C)
            {
                pArg1->n70 = (pArg1->n70 << pArg1->n80 ^ ((unsigned char*)pArg1->p50)[nLocal4 + 2]) & pArg1->n7C;
                ((unsigned short*)pArg1->p60)[nLocal4 & pArg1->n4C] = ((unsigned short*)pArg1->p68)[pArg1->n70];
                ((unsigned short*)pArg1->p68)[pArg1->n70] = *(unsigned short*)((char*)&nLocal4 + 0);
                ++nLocal4;
                --pArg1->n170C;
                if (pArg1->n9C + pArg1->n170C < 3)
                {
                    break;
                }
            }
        }
    } while (pArg1->n9C < 262 && pArg1->p00->n08);
    if (pArg1->n1718 < pArg1->n58)
    {
        unsigned int nLocal5 = pArg1->n94 + pArg1->n9C;
        unsigned int nLocal6;
        if (pArg1->n1718 < nLocal5)
        {
            nLocal6 = pArg1->n58 - nLocal5;
            if (nLocal6 > 258)
            {
                nLocal6 = 258;
            }
            memset((char*)pArg1->p50 + nLocal5, 0, (unsigned long long)nLocal6);
            pArg1->n1718 = nLocal5 + nLocal6;
            return;
        }
        if (pArg1->n1718 < nLocal5 + 258)
        {
            nLocal6 = nLocal5 + 258 - pArg1->n1718;
            if (nLocal6 > pArg1->n58 - pArg1->n1718)
            {
                nLocal6 = pArg1->n58 - pArg1->n1718;
            }
            memset((char*)pArg1->p50 + pArg1->n1718, 0, (unsigned long long)nLocal6);
            pArg1->n1718 += nLocal6;
        }
    }
}

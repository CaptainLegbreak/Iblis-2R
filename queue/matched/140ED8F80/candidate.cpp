struct Element_140ED8F80
{
    unsigned char unk0x00[16];
};

void* sub_00000001402DCFB0(void* pElement); // 0x00000001402DCFB0

struct Obj_140ED8F80
{
    int n00;
    long long n08;
    long long n10;
    long long n18;
    long long n20;
    long long n28;
    long long n30;
    long long n38;
    long long n40;
    long long n48;
    int n50;
    long long n58;
    long long* p60;
    Element_140ED8F80 aItems[2];
    char unk_pad[16];
    long long aTail[2];
};

// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140ED8F80
Obj_140ED8F80* sub_0000000140ED8F80(Obj_140ED8F80* pThis, long long u1_, long long u2_)
{
    long long* pTail = pThis->aTail;
    pThis->n00 = 0;
    pThis->n08 = 0;
    pThis->n10 = 0;
    pThis->n18 = 0;
    pThis->n20 = 0;
    pThis->n28 = 0;
    pThis->n30 = 0;
    pThis->n38 = 0;
    pThis->n40 = 0;
    pThis->n48 = 0;
    pThis->n50 = 0;
    pThis->n58 = 0;
    pThis->p60 = pTail;
    Element_140ED8F80* pElement = pThis->aItems;
    unsigned long long nCount = 2;
    while (nCount--)
    {
        sub_00000001402DCFB0(pElement);
        pElement++;
    }
    pTail[0] = 0;
    pTail[1] = 0;
    return pThis;
}

struct Element_14092A970
{
    int unk0x00[3];
};

void* sub_00000001403264A0(void* pElement);   // 0x00000001403264A0

struct Obj_14092A970
{
    int n00;                                // 0x00
    long long n08;                          // 0x08
    int n10;                                // 0x10
    long long n18;                          // 0x18
    union
    {
        long long n20q;                     // 0x20
        float n20;                          // 0x20
    };
    long long n28;                          // 0x28
    int n30;                                // 0x30
    long long n38;                          // 0x38
    int n40;                                // 0x40
    int unk0x44;
    short n48;                              // 0x48
    char n4A;                               // 0x4A
    Element_14092A970 aItems[2];            // 0x4C
    long long n68;                          // 0x68
    int n70;                                // 0x70
    long long n78;                          // 0x78
    int n80;                                // 0x80
};

// 0x000000014092A970
Obj_14092A970* sub_000000014092A970(Obj_14092A970* pThis)
{
    pThis->n20q = 0;
    pThis->n18 = 0;
    pThis->n00 = 0;
    pThis->n08 = 0;
    pThis->n10 = 0;
    pThis->n20 = 0.0f;
    pThis->n38 = 0;
    pThis->n40 = 0;
    Element_14092A970* pElement = pThis->aItems;
    unsigned long long nCount = 2;
    while (nCount--)
    {
        sub_00000001403264A0(pElement);
        pElement++;
    }
    pThis->n68 = 0;
    pThis->n70 = 0;
    pThis->n78 = 0;
    pThis->n80 = 0;
    pThis->n00 = 0;
    pThis->n08 = 0;
    pThis->n10 = 0;
    pThis->n20 = 0.0f;
    pThis->n28 = 0;
    pThis->n30 = 0;
    pThis->n48 = 0;
    pThis->n4A = 0;
    return pThis;
}

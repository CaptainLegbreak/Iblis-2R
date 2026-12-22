// Moves an object down by its own step: adds the step (+0x62) to the offset at +0x1A and the count (+0x60) to +0x18,
// the rate (+0x98) to the total at +0x50, shifts each of the count entries of the array at +0x78 by the old offset,
// then hands the object on to 0x1409D6170.
struct Object_1409D61F0;
void sub_00000001409D6170(Object_1409D61F0* pObject);   // 0x00000001409D6170

struct Object_1409D61F0
{
    char pad00[0x18];
    short n18;                  // 0x18
    short n1A;                  // 0x1A
    char pad1C[0x50 - 0x1C];
    int n50;                    // 0x50
    char pad54[0x60 - 0x54];
    short n60;                  // 0x60
    short n62;                  // 0x62
    char pad64[0x78 - 0x64];
    short* pValues;             // 0x78
    char pad80[0x98 - 0x80];
    int n98;                    // 0x98
};

// 0x00000001409D61F0
void sub_00000001409D61F0(Object_1409D61F0* pObject)
{
    if (!pObject)
        return;
    int nCount = *(short volatile*)&pObject->n60;
    int nOffset = pObject->n1A;
    pObject->n1A = nOffset + pObject->n62;
    pObject->n18 += pObject->n60;
    pObject->n50 += pObject->n98;
    for (int i = 0; i < nCount; ++i)
        pObject->pValues[i] += nOffset;
    sub_00000001409D6170(pObject);
}

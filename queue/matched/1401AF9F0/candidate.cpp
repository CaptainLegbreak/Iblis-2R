struct Object_1401B0260
{
    char aData[0x110];
};

struct Owner_1401AF9F0
{
    char aUnk00[0x38];
    Object_1401B0260* pFirst;   // 0x38
    Object_1401B0260* pLast;    // 0x40
};

void sub_00000001401B0260(Object_1401B0260* pThis);   // 0x00000001401B0260

// Destroys every element of the vector and empties it.
// 0x00000001401AF9F0
void sub_00000001401AF9F0(Owner_1401AF9F0* pThis)
{
    Object_1401B0260* pLast = pThis->pLast;
    for (Object_1401B0260* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_00000001401B0260(pElement);
    pThis->pLast = pThis->pFirst;
}

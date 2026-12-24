struct Object_140172910
{
    char aData[0x110];
};

struct Owner_1401720A0
{
    char aUnk00[0x38];
    Object_140172910* pFirst;   // 0x38
    Object_140172910* pLast;    // 0x40
};

void sub_0000000140172910(Object_140172910* pThis);   // 0x0000000140172910

// Destroys every element of the vector and empties it.
// 0x00000001401720A0
void sub_00000001401720A0(Owner_1401720A0* pThis)
{
    Object_140172910* pLast = pThis->pLast;
    for (Object_140172910* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_0000000140172910(pElement);
    pThis->pLast = pThis->pFirst;
}

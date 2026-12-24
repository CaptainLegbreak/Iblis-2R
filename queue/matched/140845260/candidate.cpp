// Ported by tools/clone_port.py from the verified 0x0000000140171D20 (sub_0000000140171D20): the same code once relocations are masked.
struct Element_140171D20
{
    char aData[0x250];
};

struct Owner_140171D20
{
    char aUnk00[0x38];
    Element_140171D20* pFirst;   // 0x38
    Element_140171D20* pLast;    // 0x40
};

void sub_0000000140845F10(Element_140171D20* pElement);   // 0x0000000140845F10
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x0000000140845260
void sub_0000000140845260(Owner_140171D20* pThis)
{
    Element_140171D20* pLast = pThis->pLast;
    for (Element_140171D20* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_0000000140845F10(pElement);
    pThis->pLast = pThis->pFirst;
}

// Ported by tools/clone_port.py from the verified 0x00000001405ADA50 (sub_00000001405ADA50): the same code once relocations are masked.
struct Element_1405ADA50
{
    char aData[0x100];
};

struct Owner_1405ADA50
{
    char aUnk00[0x38];
    Element_1405ADA50* pFirst;   // 0x38
    Element_1405ADA50* pLast;    // 0x40
};

void sub_00000001405B0880(Element_1405ADA50* pElement);   // 0x00000001405B0880
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x00000001405ADA50
void sub_00000001405ADA50(Owner_1405ADA50* pThis)
{
    Element_1405ADA50* pLast = pThis->pLast;
    for (Element_1405ADA50* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_00000001405B0880(pElement);
    pThis->pLast = pThis->pFirst;
}

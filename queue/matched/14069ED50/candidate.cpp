// Ported by tools/clone_port.py from the verified 0x000000014069ED50 (sub_000000014069ED50): the same code once relocations are masked.
struct Element_14069ED50
{
    char aData[0xB98];
};

struct Owner_14069ED50
{
    char aUnk00[0x38];
    Element_14069ED50* pFirst;   // 0x38
    Element_14069ED50* pLast;    // 0x40
};

void sub_0000000140077270(Element_14069ED50* pElement);   // 0x0000000140077270
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x000000014069ED50
void sub_000000014069ED50(Owner_14069ED50* pThis)
{
    Element_14069ED50* pLast = pThis->pLast;
    for (Element_14069ED50* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_0000000140077270(pElement);
    pThis->pLast = pThis->pFirst;
}

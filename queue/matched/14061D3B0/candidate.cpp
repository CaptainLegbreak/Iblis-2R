// Ported by tools/clone_port.py from the verified 0x000000014061D3B0 (sub_000000014061D3B0): the same code once relocations are masked.
struct Element_14061D3B0
{
    char aData[0x100];
};

struct Owner_14061D3B0
{
    char aUnk00[0x38];
    Element_14061D3B0* pFirst;   // 0x38
    Element_14061D3B0* pLast;    // 0x40
};

void sub_00000001406201D0(Element_14061D3B0* pElement);   // 0x00000001406201D0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x000000014061D3B0
void sub_000000014061D3B0(Owner_14061D3B0* pThis)
{
    Element_14061D3B0* pLast = pThis->pLast;
    for (Element_14061D3B0* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_00000001406201D0(pElement);
    pThis->pLast = pThis->pFirst;
}

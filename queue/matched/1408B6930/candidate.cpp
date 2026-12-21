// Ported by tools/clone_port.py from the verified 0x00000001408B6930 (sub_00000001408B6930): the same code once relocations are masked.
struct Element_1408B6930
{
    char aData[0x148];
};

struct Owner_1408B6930
{
    char aUnk00[0x38];
    Element_1408B6930* pFirst;   // 0x38
    Element_1408B6930* pLast;    // 0x40
};

void sub_00000001405A1CA0(Element_1408B6930* pElement);   // 0x00000001405A1CA0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x00000001408B6930
void sub_00000001408B6930(Owner_1408B6930* pThis)
{
    Element_1408B6930* pLast = pThis->pLast;
    for (Element_1408B6930* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_00000001405A1CA0(pElement);
    pThis->pLast = pThis->pFirst;
}

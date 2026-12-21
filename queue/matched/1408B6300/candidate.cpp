// Ported by tools/clone_port.py from the verified 0x00000001408B6300 (sub_00000001408B6300): the same code once relocations are masked.
struct Element_1408B6300
{
    char aData[0x2D0];
};

struct Owner_1408B6300
{
    char aUnk00[0x38];
    Element_1408B6300* pFirst;   // 0x38
    Element_1408B6300* pLast;    // 0x40
};

void sub_00000001408B7170(Element_1408B6300* pElement);   // 0x00000001408B7170
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x00000001408B6300
void sub_00000001408B6300(Owner_1408B6300* pThis)
{
    Element_1408B6300* pLast = pThis->pLast;
    for (Element_1408B6300* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_00000001408B7170(pElement);
    pThis->pLast = pThis->pFirst;
}

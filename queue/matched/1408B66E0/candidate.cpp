// Ported by tools/clone_port.py from the verified 0x00000001401AF670 (sub_00000001401AF670): the same code once relocations are masked.
struct Element_1401AF670
{
    char aData[0x250];
};

struct Owner_1401AF670
{
    char aUnk00[0x38];
    Element_1401AF670* pFirst;   // 0x38
    Element_1401AF670* pLast;    // 0x40
};

void sub_00000001408B7390(Element_1401AF670* pElement);   // 0x00000001408B7390
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x00000001408B66E0
void sub_00000001408B66E0(Owner_1401AF670* pThis)
{
    Element_1401AF670* pLast = pThis->pLast;
    for (Element_1401AF670* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_00000001408B7390(pElement);
    pThis->pLast = pThis->pFirst;
}

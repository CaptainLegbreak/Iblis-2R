// Ported by tools/clone_port.py from the verified 0x00000001408454B0 (sub_00000001408454B0): the same code once relocations are masked.
struct Element_1408454B0
{
    char aData[0x148];
};

struct Owner_1408454B0
{
    char aUnk00[0x38];
    Element_1408454B0* pFirst;   // 0x38
    Element_1408454B0* pLast;    // 0x40
};

void sub_0000000140533370(Element_1408454B0* pElement);   // 0x0000000140533370
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x00000001408454B0
void sub_00000001408454B0(Owner_1408454B0* pThis)
{
    Element_1408454B0* pLast = pThis->pLast;
    for (Element_1408454B0* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_0000000140533370(pElement);
    pThis->pLast = pThis->pFirst;
}

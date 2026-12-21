// Ported by tools/clone_port.py from the verified 0x000000014070EA50 (sub_000000014070EA50): the same code once relocations are masked.
struct Element_14070EA50
{
    char aData[0xB98];
};

struct Owner_14070EA50
{
    char aUnk00[0x38];
    Element_14070EA50* pFirst;   // 0x38
    Element_14070EA50* pLast;    // 0x40
};

void sub_0000000140085F80(Element_14070EA50* pElement);   // 0x0000000140085F80
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x000000014070EA50
void sub_000000014070EA50(Owner_14070EA50* pThis)
{
    Element_14070EA50* pLast = pThis->pLast;
    for (Element_14070EA50* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_0000000140085F80(pElement);
    pThis->pLast = pThis->pFirst;
}

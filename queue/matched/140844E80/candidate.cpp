// Ported by tools/clone_port.py from the verified 0x0000000140844E80 (sub_0000000140844E80): the same code once relocations are masked.
struct Element_140844E80
{
    char aData[0x2D0];
};

struct Owner_140844E80
{
    char aUnk00[0x38];
    Element_140844E80* pFirst;   // 0x38
    Element_140844E80* pLast;    // 0x40
};

void sub_0000000140845CF0(Element_140844E80* pElement);   // 0x0000000140845CF0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Destroys every element of the vector and empties it.
// 0x0000000140844E80
void sub_0000000140844E80(Owner_140844E80* pThis)
{
    Element_140844E80* pLast = pThis->pLast;
    for (Element_140844E80* pElement = pThis->pFirst; pElement != pLast; ++pElement)
        sub_0000000140845CF0(pElement);
    pThis->pLast = pThis->pFirst;
}

// Clears the list: destroys every element, then marks it empty.

struct Element_14059F370;
void sub_00000001405A25B0(Element_14059F370* pElement);   // 0x00000001405A25B0

struct Slot_14059F370
{
    char aData[0x30];
};

struct Owner_14059F370
{
    char aUnk00[0x38];
    Slot_14059F370* pBegin;   // 0x38
    Slot_14059F370* pEnd;     // 0x40
};

// 0x000000014059F370
void sub_000000014059F370(Owner_14059F370* pThis)
{
    Slot_14059F370* pEnd = pThis->pEnd;
    for (Slot_14059F370* p = pThis->pBegin; p != pEnd; ++p)
        sub_00000001405A25B0((Element_14059F370*)p);
    pThis->pEnd = pThis->pBegin;
}

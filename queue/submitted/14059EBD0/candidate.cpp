// Clears the list: destroys every element, then marks it empty.

struct Element_14059EBD0;
void sub_00000001405A3410(Element_14059EBD0* pElement);   // 0x00000001405A3410

struct Slot_14059EBD0
{
    char aData[0x30];
};

struct Owner_14059EBD0
{
    char aUnk00[0x38];
    Slot_14059EBD0* pBegin;   // 0x38
    Slot_14059EBD0* pEnd;     // 0x40
};

// 0x000000014059EBD0
void sub_000000014059EBD0(Owner_14059EBD0* pThis)
{
    Slot_14059EBD0* pEnd = pThis->pEnd;
    for (Slot_14059EBD0* p = pThis->pBegin; p != pEnd; ++p)
        sub_00000001405A3410((Element_14059EBD0*)p);
    pThis->pEnd = pThis->pBegin;
}

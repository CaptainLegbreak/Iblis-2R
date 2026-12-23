// Clears the list: destroys every element, then marks it empty.

struct Owner_1405A2720;
void sub_00000001405A2720(Owner_1405A2720* pThis);   // 0x00000001405A2720

struct Slot_14059FFF0
{
    char aData[0x38];
};

struct Owner_14059FFF0
{
    char aUnk00[0x38];
    Slot_14059FFF0* pBegin;   // 0x38
    Slot_14059FFF0* pEnd;     // 0x40
};

// 0x000000014059FFF0
void sub_000000014059FFF0(Owner_14059FFF0* pThis)
{
    Slot_14059FFF0* pEnd = pThis->pEnd;
    for (Slot_14059FFF0* p = pThis->pBegin; p != pEnd; ++p)
        sub_00000001405A2720((Owner_1405A2720*)p);
    pThis->pEnd = pThis->pBegin;
}

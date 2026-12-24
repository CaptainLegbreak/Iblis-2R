// Clears the list: destroys every element, then marks it empty.

struct Element_1405302A0;
void sub_0000000140534AE0(Element_1405302A0* pElement);   // 0x0000000140534AE0

struct Slot_1405302A0
{
    char aData[0x30];
};

struct Owner_1405302A0
{
    char aUnk00[0x38];
    Slot_1405302A0* pBegin;   // 0x38
    Slot_1405302A0* pEnd;     // 0x40
};

// 0x00000001405302A0
void sub_00000001405302A0(Owner_1405302A0* pThis)
{
    Slot_1405302A0* pEnd = pThis->pEnd;
    for (Slot_1405302A0* p = pThis->pBegin; p != pEnd; ++p)
        sub_0000000140534AE0((Element_1405302A0*)p);
    pThis->pEnd = pThis->pBegin;
}

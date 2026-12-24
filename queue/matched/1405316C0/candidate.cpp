// Clears the list: destroys every element, then marks it empty.

struct Owner_140533DF0;
void sub_0000000140533DF0(Owner_140533DF0* pThis);   // 0x0000000140533DF0

struct Slot_1405316C0
{
    char aData[0x38];
};

struct Owner_1405316C0
{
    char aUnk00[0x38];
    Slot_1405316C0* pBegin;   // 0x38
    Slot_1405316C0* pEnd;     // 0x40
};

// 0x00000001405316C0
void sub_00000001405316C0(Owner_1405316C0* pThis)
{
    Slot_1405316C0* pEnd = pThis->pEnd;
    for (Slot_1405316C0* p = pThis->pBegin; p != pEnd; ++p)
        sub_0000000140533DF0((Owner_140533DF0*)p);
    pThis->pEnd = pThis->pBegin;
}

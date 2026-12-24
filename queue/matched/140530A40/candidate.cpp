// Clears the list: destroys every element, then marks it empty.

struct Element_140530A40;
void sub_0000000140533C80(Element_140530A40* pElement);   // 0x0000000140533C80

struct Slot_140530A40
{
    char aData[0x30];
};

struct Owner_140530A40
{
    char aUnk00[0x38];
    Slot_140530A40* pBegin;   // 0x38
    Slot_140530A40* pEnd;     // 0x40
};

// 0x0000000140530A40
void sub_0000000140530A40(Owner_140530A40* pThis)
{
    Slot_140530A40* pEnd = pThis->pEnd;
    for (Slot_140530A40* p = pThis->pBegin; p != pEnd; ++p)
        sub_0000000140533C80((Element_140530A40*)p);
    pThis->pEnd = pThis->pBegin;
}

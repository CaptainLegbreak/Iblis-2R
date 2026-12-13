// Clears the list: destroys every element, then marks it empty.


void sub_0000000140085E30(void* pObject);   // 0x0000000140085E30
// iblis: differs the destructor takes only the object; the other declarations disagree with each other (char*, and char* with three extra parameters)

struct Slot_140575570
{
    char aData[0x28];
};

struct Owner_140575570
{
    char aUnk00[0x38];
    Slot_140575570* pBegin;   // 0x38
    Slot_140575570* pEnd;     // 0x40
};

// 0x0000000140575570
void sub_0000000140575570(Owner_140575570* pThis)
{
    Slot_140575570* pEnd = pThis->pEnd;
    for (Slot_140575570* p = pThis->pBegin; p != pEnd; ++p)
        sub_0000000140085E30((char*)p + 8);
    pThis->pEnd = pThis->pBegin;
}

// Clears the list: destroys every element, then marks it empty.


void Member_14006EFD0(void* pObject);   // 0x0000000140077120
// iblis: differs the destructor takes only the object; the other declarations disagree with each other (char*, and char* with three extra parameters)

struct Slot_140506B60
{
    char aData[0x28];
};

struct Owner_140506B60
{
    char aUnk00[0x38];
    Slot_140506B60* pBegin;   // 0x38
    Slot_140506B60* pEnd;     // 0x40
};

// 0x0000000140506B60
void sub_0000000140506B60(Owner_140506B60* pThis)
{
    Slot_140506B60* pEnd = pThis->pEnd;
    for (Slot_140506B60* p = pThis->pBegin; p != pEnd; ++p)
        Member_14006EFD0((char*)p + 8);
    pThis->pEnd = pThis->pBegin;
}

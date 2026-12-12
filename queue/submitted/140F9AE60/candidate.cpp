struct Object_140F9AE60 { char unk0x00[0x1D8]; unsigned char bA; unsigned char bB; };
void sub_0000000140F9AEB0(Object_140F9AE60* pObject, int nFlags);   // 0x0000000140F9AEB0
// 0x0000000140F9AE60
void sub_0000000140F9AE60(Object_140F9AE60* pObject, unsigned int nFlags)
{
    unsigned char bA = ((nFlags >> 2) & 1) | pObject->bA;
    unsigned char bB = ((nFlags >> 3) & 1) | pObject->bB;
    if (bA != pObject->bA || bB != pObject->bB)
    {
        pObject->bB = bB;
        pObject->bA = bA;
        sub_0000000140F9AEB0(pObject, 0);
    }
}

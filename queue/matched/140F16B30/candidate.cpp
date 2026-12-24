struct Object_140F16B30 { char unk0x00[0x1D8]; unsigned char bA; unsigned char bB; };
bool sub_0000000140F16B80(void* pThis, bool bFlag);   // 0x0000000140F16B80
// 0x0000000140F16B30
void sub_0000000140F16B30(Object_140F16B30* pObject, unsigned int nFlags)
{
    unsigned char bA = ((nFlags >> 2) & 1) | pObject->bA;
    unsigned char bB = ((nFlags >> 3) & 1) | pObject->bB;
    if (bA != pObject->bA || bB != pObject->bB)
    {
        pObject->bB = bB;
        pObject->bA = bA;
        sub_0000000140F16B80((void*)pObject, 0);
    }
}

// Copies the source's shared part into both of this object's slots, then copies the rest.
void sub_0000000140980580(void* pTarget, void* pSource);   // 0x0000000140980580
void sub_0000000140988A90(void* pThis, void* pSource);   // 0x0000000140988A90

// 0x00000001409886B0
void sub_00000001409886B0(char* pThis, char* pSource)
{
    sub_0000000140980580(pThis + 0xE0, pSource + 0x348);
    sub_0000000140980580(pThis + 0x190, pSource + 0x348);
    sub_0000000140988A90(pThis, pSource);
}

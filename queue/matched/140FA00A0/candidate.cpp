struct Object_140F0A5F0;
void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

// 0x0000000140FA00A0
void sub_0000000140FA00A0(char* pThis)
{
    *(void**)(pThis + 0x60) = 0;
    *(void**)(pThis + 0x68) = 0;
    sub_0000000140F0A5F0((Object_140F0A5F0*)pThis);
}

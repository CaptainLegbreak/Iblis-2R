struct Object_140E862C0;
void sub_0000000140E862C0(Object_140E862C0* pThis);   // 0x0000000140E862C0

// 0x0000000140F1BD70
void sub_0000000140F1BD70(char* pThis)
{
    *(void**)(pThis + 0x60) = 0;
    *(void**)(pThis + 0x68) = 0;
    sub_0000000140E862C0((Object_140E862C0*)pThis);
}

struct Panel_1406145D0;
void sub_00000001406145D0(Panel_1406145D0* pThis);   // 0x00000001406145D0

// 0x00000001406132B0
void sub_00000001406132B0(char* pThis)
{
    if (pThis[0xA20])
        sub_00000001406145D0((Panel_1406145D0*)pThis);
}

int sub_00000001400D34A0();   // 0x00000001400D34A0
void* sub_00000001400E2280();   // 0x00000001400E2280
void sub_0000000140D2F020(void* pObject, int bValue);   // 0x0000000140D2F020
// iblis: differs this caller passes a second argument the verified body (0x140D2F020) never reads

// 0x0000000140119E90
void sub_0000000140119E90()
{
    int nValue = sub_00000001400D34A0();
    void* pObject = sub_00000001400E2280();
    sub_0000000140D2F020(pObject, nValue == 0);
}

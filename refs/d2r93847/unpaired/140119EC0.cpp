int sub_00000001400D3490();   // 0x00000001400D3490
void* sub_00000001400E2160();   // 0x00000001400E2160
void sub_0000000140D2F020(void* pObject, int bValue);   // 0x0000000140D2F020
// iblis: differs this caller passes a second argument the verified body (0x140D2F020) never reads

// 0x0000000140119EC0
void sub_0000000140119EC0()
{
    int nValue = sub_00000001400D3490();
    void* pObject = sub_00000001400E2160();
    sub_0000000140D2F020(pObject, nValue == 0);
}

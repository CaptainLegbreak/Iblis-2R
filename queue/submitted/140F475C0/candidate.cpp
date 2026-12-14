void sub_0000000140F44220(void* pTable);   // 0x0000000140F44220
void sub_0000000140F44410(void* pTable);   // 0x0000000140F44410
void sub_0000000140F44600(void* pTable);   // 0x0000000140F44600
void sub_0000000140F447F0(void* pTable);   // 0x0000000140F447F0
void sub_0000000140F449D0(void* pTable);   // 0x0000000140F449D0
void sub_0000000140F44BB0(void* pTable);   // 0x0000000140F44BB0
void sub_0000000140F44D90(void* pTable);   // 0x0000000140F44D90
void sub_0000000140F44F80(void* pTable);   // 0x0000000140F44F80
void sub_0000000140F45170(void* pTable);   // 0x0000000140F45170
void sub_0000000140F45360(void* pTable);   // 0x0000000140F45360

// Tears down the ten tables of this set, last table first.
// 0x0000000140F475C0
void* sub_0000000140F475C0(void* pThis)
{
    sub_0000000140F44220(reinterpret_cast<char*>(pThis) + 0x5a770);
    sub_0000000140F44410(reinterpret_cast<char*>(pThis) + 0x50600);
    sub_0000000140F44600(reinterpret_cast<char*>(pThis) + 0x46490);
    sub_0000000140F447F0(reinterpret_cast<char*>(pThis) + 0x3eb20);
    sub_0000000140F449D0(reinterpret_cast<char*>(pThis) + 0x3b230);
    sub_0000000140F44BB0(reinterpret_cast<char*>(pThis) + 0x35d40);
    sub_0000000140F44D90(reinterpret_cast<char*>(pThis) + 0x30c50);
    sub_0000000140F44F80(reinterpret_cast<char*>(pThis) + 0x16ae0);
    sub_0000000140F45170(reinterpret_cast<char*>(pThis) + 0xc170);
    sub_0000000140F45360(pThis);
    return pThis;
}

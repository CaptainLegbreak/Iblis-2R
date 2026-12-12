// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

void* sub_0000000140823D10();   // 0x0000000140823D10
void* sub_00000001401D5E40();   // 0x00000001401D5E40
void sub_00000001400A77F0(void* pTable, void** ppKey);   // 0x00000001400A77F0

// 0x0000000140032FC0
void sub_0000000140032FC0()
{
    void* pTable = sub_0000000140823D10();
    void* pKey = sub_00000001401D5E40();
    sub_00000001400A77F0(pTable, &pKey);
}

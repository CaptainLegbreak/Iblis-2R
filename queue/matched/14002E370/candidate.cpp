// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

void* sub_0000000140823D10();   // 0x0000000140823D10
void* sub_00000001400A9770();   // 0x00000001400A9770
void sub_00000001400A77F0(void* pTable, void** ppKey);   // 0x00000001400A77F0

// 0x000000014002E370
void sub_000000014002E370()
{
    void* pTable = sub_0000000140823D10();
    void* pKey = sub_00000001400A9770();
    sub_00000001400A77F0(pTable, &pKey);
}

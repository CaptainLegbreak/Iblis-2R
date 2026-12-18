// Closes UI var 0x17 (state and value both reset to 0) while the object at 0x142A905F0 exists.

void sub_00000001400C7D30(int nUIVar, int nState);   // 0x00000001400C7D30
void sub_00000001400CD7C0(int nId, int nValue);   // 0x00000001400CD7C0
extern void* g_0000000142A905F0;   // 0x0000000142A905F0

// 0x0000000140197BA0
void sub_0000000140197BA0()
{
    if (g_0000000142A905F0)
    {
        sub_00000001400C7D30(0x17, 0);
        sub_00000001400CD7C0(0x17, 0);
    }
}

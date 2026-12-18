// Forwarder: calls 0x141007970 on the object 0x1410079A0 returns with the two arguments. Written from the
// disassembly.

void* sub_00000001410079A0();   // 0x00000001410079A0
void sub_0000000141007970(void* pManager, void* pObject, int nValue);   // 0x0000000141007970

// 0x0000000140E92DD0
void sub_0000000140E92DD0(void* pObject, int nValue)
{
    void* pManager = sub_00000001410079A0();
    sub_0000000141007970(pManager, pObject, nValue);
}

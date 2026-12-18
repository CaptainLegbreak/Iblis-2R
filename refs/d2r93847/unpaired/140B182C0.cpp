// When 0x140A74350 accepts the object, runs 0x140B19AD0 and 0x140B18F30 on it. Written from the disassembly.

unsigned char sub_0000000140A74350(void* pObject);   // 0x0000000140A74350
void sub_0000000140B19AD0(void* pObject);   // 0x0000000140B19AD0
void sub_0000000140B18F30(void* pObject);   // 0x0000000140B18F30

// 0x0000000140B182C0
bool sub_0000000140B182C0(void* pObject)
{
    if (!sub_0000000140A74350(pObject))
        return false;
    sub_0000000140B19AD0(pObject);
    sub_0000000140B18F30(pObject);
    return true;
}

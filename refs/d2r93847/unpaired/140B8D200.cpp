// Destructor body: runs the member destructors 0x140B8D020 (+0xC0), 0x140B8D150 (+0x48), 0x140B8CFA0 (+0x38) and
// the base 0x140B8D0A0. Written from the disassembly as a plain function.

void sub_0000000140B8D020(void* pMember);   // 0x0000000140B8D020
void sub_0000000140B8D150(void* pMember);   // 0x0000000140B8D150
void sub_0000000140B8CFA0(void* pMember);   // 0x0000000140B8CFA0
void sub_0000000140B8D0A0(void* pObject);   // 0x0000000140B8D0A0

// 0x0000000140B8D200
void sub_0000000140B8D200(unsigned char* pObject)
{
    sub_0000000140B8D020(pObject + 0xC0);
    sub_0000000140B8D150(pObject + 0x48);
    sub_0000000140B8CFA0(pObject + 0x38);
    sub_0000000140B8D0A0(pObject);
}

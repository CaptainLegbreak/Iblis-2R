// Runs 0x140B08060(false), 0x140B07520(true), 0x140B07330(true) and 0x140A7A0C0 on the object. Written from the
// disassembly.

void sub_0000000140B08060(void* pObject, bool bValue);   // 0x0000000140B08060
void sub_0000000140B07520(void* pObject, bool bFlag);   // 0x0000000140B07520
void sub_0000000140B07330(void* pObject, bool bFlag);   // 0x0000000140B07330
void sub_0000000140A7A0C0(void* pObject);   // 0x0000000140A7A0C0

// 0x0000000140B06E00
void sub_0000000140B06E00(void* pObject)
{
    sub_0000000140B08060(pObject, false);
    sub_0000000140B07520(pObject, true);
    sub_0000000140B07330(pObject, true);
    sub_0000000140A7A0C0(pObject);
}

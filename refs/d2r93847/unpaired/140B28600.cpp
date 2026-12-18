// Runs 0x140B28670, then 0x140A7CA50, on the object; always true.

bool sub_0000000140B28670(void* pObject);   // 0x0000000140B28670
bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140B28600
bool sub_0000000140B28600(void* pObject)
{
    sub_0000000140B28670(pObject);
    sub_0000000140A7CA50(pObject);
    return true;
}

// Runs 0x140B08060 with true, then 0x140A7CA50, on the object; always true.

void sub_0000000140B08060(void* pObject, bool bValue);   // 0x0000000140B08060
bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140B07F40
bool sub_0000000140B07F40(void* pObject)
{
    sub_0000000140B08060(pObject, true);
    sub_0000000140A7CA50(pObject);
    return true;
}

// Runs 0x140AB98B0, then 0x140A7CA50, on the object; always true.

bool sub_0000000140AB98B0(void* pObject);   // 0x0000000140AB98B0
bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140AB8FB0
bool sub_0000000140AB8FB0(void* pObject)
{
    sub_0000000140AB98B0(pObject);
    sub_0000000140A7CA50(pObject);
    return true;
}

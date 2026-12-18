// Runs 0x140B00080 with true, then 0x140A7CA50, on the object; always true.

void sub_0000000140B00080(void* pObject, bool bValue);   // 0x0000000140B00080
bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140B00B60
bool sub_0000000140B00B60(void* pObject)
{
    sub_0000000140B00080(pObject, true);
    sub_0000000140A7CA50(pObject);
    return true;
}

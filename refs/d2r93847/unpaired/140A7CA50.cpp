// Runs 0x140A79C60, then 0x140A74100, on the object; always true.

bool sub_0000000140A79C60(void* pObject);   // 0x0000000140A79C60
bool sub_0000000140A74100(void* pObject);   // 0x0000000140A74100

// 0x0000000140A7CA50
bool sub_0000000140A7CA50(void* pObject)
{
    sub_0000000140A79C60(pObject);
    sub_0000000140A74100(pObject);
    return true;
}

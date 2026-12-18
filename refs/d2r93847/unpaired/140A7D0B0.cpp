// Runs 0x140A7A330, then 0x140A74100, on the object; always true.

bool sub_0000000140A7A330(void* pObject);   // 0x0000000140A7A330
bool sub_0000000140A74100(void* pObject);   // 0x0000000140A74100

// 0x0000000140A7D0B0
bool sub_0000000140A7D0B0(void* pObject)
{
    sub_0000000140A7A330(pObject);
    sub_0000000140A74100(pObject);
    return true;
}

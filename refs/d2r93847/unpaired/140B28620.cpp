// Runs 0x140B288A0, then 0x140A7CA50, on the object; always true.

bool sub_0000000140B288A0(void* pObject);   // 0x0000000140B288A0
bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140B28620
bool sub_0000000140B28620(void* pObject)
{
    sub_0000000140B288A0(pObject);
    sub_0000000140A7CA50(pObject);
    return true;
}

void sub_0000000140B129D0(void* pObject, bool bValue);   // 0x0000000140B129D0
void sub_0000000140A3A880(void* pObject);   // 0x0000000140A3A880

// 0x0000000140B12DF0
bool sub_0000000140B12DF0(char* pObject)
{
    sub_0000000140B129D0(pObject, true);
    sub_0000000140A3A880(pObject + 0x1F8);
    return true;
}

// Runs 0x140EAC410 with null and the object, and returns the object.

void sub_0000000140EAC410(void* pArg, void* pObject);   // 0x0000000140EAC410

// 0x0000000140E92DA0
void* sub_0000000140E92DA0(void* pObject)
{
    sub_0000000140EAC410(nullptr, pObject);
    return pObject;
}

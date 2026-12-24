struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0

// 0x00000001406437B0
void sub_00000001406437B0(char* pThis)
{
    void* pObject = *(void**)(pThis + 0x598);
    if (pObject)
        sub_00000001406105E0((Owner_67FF80*)pObject);
}

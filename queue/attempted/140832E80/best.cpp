int* sub_0000000140832D70(void* pObject);   // 0x0000000140832D70
void sub_0000000140836780(void* pObject, int nId);   // 0x0000000140836780

// 0x0000000140832E80
void sub_0000000140832E80(void* pObject, int nId)
{
    if (--*sub_0000000140832D70(pObject) <= 0)
    {
        sub_0000000140836780(pObject, nId);
    }
}

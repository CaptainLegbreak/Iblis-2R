// Passes the address of a non-null pointer to 0x1411D9160.

void sub_00000001411D9160(void** ppObject);   // 0x00000001411D9160

// 0x00000001411C95B0
void sub_00000001411C95B0(void* pObject)
{
    if (pObject)
    {
        sub_00000001411D9160(&pObject);
    }
}

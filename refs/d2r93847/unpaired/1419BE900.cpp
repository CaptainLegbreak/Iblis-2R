// Runs 0x1419C1110 on the object and returns the object.

void sub_00000001419C1110(void* pObject);   // 0x00000001419C1110

// 0x00000001419BE900
void* sub_00000001419BE900(void* pObject)
{
    sub_00000001419C1110(pObject);
    return pObject;
}

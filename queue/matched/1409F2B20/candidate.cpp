struct D2Object1409F2B20Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_00000001409F2B60(void* p1, unsigned int n2, void* p3);   // 0x00000001409F2B60

// 0x00000001409F2B20
void sub_00000001409F2B20(D2Object1409F2B20Strc* pObject, void* p1, unsigned int n2)
{
    sub_00000001409F2B60(p1, n2, pObject->p8);
}

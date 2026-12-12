struct D2Object140A6C830Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_0000000140A6C870(void* p1, unsigned int n2, void* p3);   // 0x0000000140A6C870

// 0x0000000140A6C830
void sub_0000000140A6C830(D2Object140A6C830Strc* pObject, void* p1, unsigned int n2)
{
    sub_0000000140A6C870(p1, n2, pObject->p8);
}

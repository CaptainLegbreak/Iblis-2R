struct D2Object1412F48D0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_00000001412F3230(void* p);   // 0x00000001412F3230

// 0x00000001412F48D0
bool sub_00000001412F48D0(D2Object1412F48D0Strc* pObject)
{
    sub_00000001412F3230(pObject->p8);
    return true;
}

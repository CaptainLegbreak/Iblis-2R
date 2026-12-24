struct D2Object1412AB0E0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_00000001412AAAD0(void* p);   // 0x00000001412AAAD0

// 0x00000001412AB0E0
bool sub_00000001412AB0E0(D2Object1412AB0E0Strc* pObject)
{
    sub_00000001412AAAD0(pObject->p8);
    return true;
}

struct D2Object1412D0D60Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_00000001412D00D0(void* p);   // 0x00000001412D00D0

// 0x00000001412D0D60
bool sub_00000001412D0D60(D2Object1412D0D60Strc* pObject)
{
    sub_00000001412D00D0(pObject->p8);
    return true;
}

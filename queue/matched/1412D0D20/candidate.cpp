struct D2Object1412D0D20Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_00000001412C87A0(void* p);   // 0x00000001412C87A0

// 0x00000001412D0D20
bool sub_00000001412D0D20(D2Object1412D0D20Strc* pObject)
{
    sub_00000001412C87A0(pObject->p8);
    return true;
}

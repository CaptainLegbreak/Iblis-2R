struct D2Object1412B2CC0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_00000001412B02A0(void* p);   // 0x00000001412B02A0

// 0x00000001412B2CC0
bool sub_00000001412B2CC0(D2Object1412B2CC0Strc* pObject)
{
    sub_00000001412B02A0(pObject->p8);
    return true;
}

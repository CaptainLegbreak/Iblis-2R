struct D2Object1412B9770Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_00000001412B80C0(void* p);   // 0x00000001412B80C0

// 0x00000001412B9770
bool sub_00000001412B9770(D2Object1412B9770Strc* pObject)
{
    sub_00000001412B80C0(pObject->p8);
    return true;
}

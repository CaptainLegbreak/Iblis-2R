struct D2Object141340230Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

void sub_000000014133EB80(void* p);   // 0x000000014133EB80

// 0x0000000141340230
bool sub_0000000141340230(D2Object141340230Strc* pObject)
{
    sub_000000014133EB80(pObject->p8);
    return true;
}

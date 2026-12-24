extern void* g_00000001416A7A30[]; // 0x00000001416A7A30
void sub_0000000140130EC0(int nValue, bool bFlag); // 0x0000000140130EC0
struct Object_0000000140C3DCE0
{
    ~Object_0000000140C3DCE0();   // 0x0000000140C3DCE0
};
void Member_14006EFD0(char* pThis); // 0x0000000140077120
// iblis: differs called as a member destructor here, with only the object
struct Array_1400C3D00;
void sub_00000001400C3D00(Array_1400C3D00* pArray);   // 0x00000001400C3D00
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};

// 0x0000000140C418A0
void sub_0000000140C418A0(char* pThis)
{
    *(void***)pThis = g_00000001416A7A30;
    sub_0000000140130EC0(1, true);
    *(bool*)(pThis + 0x2DA) = false;
    ((Object_0000000140C3DCE0*)(pThis + 0x200))->~Object_0000000140C3DCE0();
    Member_14006EFD0(pThis + 0x1D8);
    sub_00000001400C3D00((Array_1400C3D00*)(pThis + 0x180));
    ((Widget_1405FEA90*)pThis)->~Widget_1405FEA90();
}

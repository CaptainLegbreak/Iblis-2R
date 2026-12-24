struct D2Object140DDB580Strc
{
    char pad0x00[0x750];
    void* p750;                         // 0x750
    char pad0x758[0x18E8 - 0x758];
    void* p18E8;                        // 0x18E8
};

void sub_00000001400027E5(void* p750, void* p18E8, int nValue);   // 0x00000001400027E5

// 0x0000000140DDB580
void sub_0000000140DDB580(D2Object140DDB580Strc* pObject, int nValue)
{
    sub_00000001400027E5(pObject->p750, pObject->p18E8, nValue);
}

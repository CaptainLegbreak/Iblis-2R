void sub_0000000140519ED8();   // 0x0000000140519ED8
struct Group_141382A20;
typedef void (*Visit_141382A20)(void* pObject, unsigned short nValue);
void sub_0000000141382A20(Group_141382A20* pThis, Visit_141382A20 pfnVisit, void* pUnused, const unsigned short* pValue);   // 0x0000000141382A20

// 0x00000001413882E0
void sub_00000001413882E0(void* pObject, unsigned short nValue, void* pArg)
{
    sub_0000000141382A20((Group_141382A20*)pObject, reinterpret_cast<void(*)(void*,unsigned short)>(sub_0000000140519ED8), pArg, (const unsigned short*)&nValue);
}

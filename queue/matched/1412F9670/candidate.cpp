void sub_00000001404ABB48();   // 0x00000001404ABB48
struct Group_1412F41D0;
typedef void (*Visit_1412F41D0)(void* pObject, unsigned short nValue);
void sub_00000001412F41D0(Group_1412F41D0* pThis, Visit_1412F41D0 pfnVisit, void* pUnused, const unsigned short* pValue);   // 0x00000001412F41D0

// 0x00000001412F9670
void sub_00000001412F9670(void* pObject, unsigned short nValue, void* pArg)
{
    sub_00000001412F41D0((Group_1412F41D0*)pObject, reinterpret_cast<void(*)(void*,unsigned short)>(sub_00000001404ABB48), pArg, (const unsigned short*)&nValue);
}

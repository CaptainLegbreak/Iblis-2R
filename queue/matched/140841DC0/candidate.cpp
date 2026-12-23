struct Registry_1406156B0;
Registry_1406156B0* sub_00000001406156B0();   // 0x00000001406156B0
void* sub_00000001406DB100();   // 0x00000001406DB100
void* Assure(void* pObject);   // 0x0000000140593AE0
void sub_000000014061CBD0(void** ppTarget, void** ppSource);   // 0x000000014061CBD0

// 0x0000000140841DC0
void sub_0000000140841DC0()
{
    sub_00000001406156B0();
    void* pSource = sub_00000001406DB100();
    void* pTarget = Assure(pSource);
    sub_000000014061CBD0(&pTarget, &pSource);
}

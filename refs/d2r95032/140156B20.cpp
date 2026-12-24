extern int g_0000000141ED0450;   // 0x0000000141ED0450
struct AutoMapCentersSetting_1400A8D60;
AutoMapCentersSetting_1400A8D60* sub_00000001400A8D60();   // 0x00000001400A8D60
struct Object_140824160;
void sub_0000000140824160(Object_140824160* pObject, int nInput);   // 0x0000000140824160

// 0x0000000140156B20
void sub_0000000140156B20()
{
    bool bFlag = g_0000000141ED0450 == 0;
    void* pObject = ((void*)sub_00000001400A8D60());
    sub_0000000140824160((Object_140824160*)pObject, bFlag);
}

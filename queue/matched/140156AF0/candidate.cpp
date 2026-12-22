extern int g_0000000141ED0468;   // 0x0000000141ED0468
struct AutoMapCentersSetting_1400A8C30;
AutoMapCentersSetting_1400A8C30* sub_00000001400A8C30();   // 0x00000001400A8C30
struct Object_140824160;
void sub_0000000140824160(Object_140824160* pObject, int nInput);   // 0x0000000140824160

// 0x0000000140156AF0
void sub_0000000140156AF0()
{
    bool bFlag = g_0000000141ED0468 == 0;
    void* pObject = ((void*)sub_00000001400A8C30());
    sub_0000000140824160((Object_140824160*)pObject, bFlag);
}

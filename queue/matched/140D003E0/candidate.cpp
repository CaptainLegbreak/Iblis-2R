struct sub_0000000140CFE680_Owner;

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A4190();   // 0x00000001400A4190
Setting_00000001400A4060* sub_00000001400A42C0();   // 0x00000001400A42C0
Setting_00000001400A4060* sub_00000001400A43F0();   // 0x00000001400A43F0
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
void sub_0000000140CFEF60(sub_0000000140CFE680_Owner* pThis);   // 0x0000000140CFEF60

struct sub_0000000140D003E0_Object
{
    char aUnk000[0x1E8];
    int nFirst;    // 0x1E8
    int nSecond;   // 0x1EC
    int nThird;    // 0x1F0
};

// 0x0000000140D003E0
void sub_0000000140D003E0(sub_0000000140D003E0_Object* pObject)
{
    pObject->nFirst = sub_0000000140823E40(((void*)sub_00000001400A4190()));
    pObject->nSecond = sub_0000000140823E40(((void*)sub_00000001400A42C0()));
    pObject->nThird = sub_0000000140823E40(((void*)sub_00000001400A43F0()));
    sub_0000000140CFEF60(reinterpret_cast<sub_0000000140CFE680_Owner*>(pObject));
}

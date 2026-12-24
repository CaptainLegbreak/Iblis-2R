struct Target_00000001409D5260;
struct Owner_00000001409D5260
{
    void ReleaseResources(Target_00000001409D5260* pTarget);   // 0x00000001409D5260
};

struct sub_00000001409E9B20_Object
{
    char unk0x00[0x10];
    void* pValue;                   // +0x10
};

// 0x00000001409E9B20
void sub_00000001409E9B20(sub_00000001409E9B20_Object* pObject)
{
    ((Owner_00000001409D5260*)pObject)->ReleaseResources((Target_00000001409D5260*)pObject->pValue);
}

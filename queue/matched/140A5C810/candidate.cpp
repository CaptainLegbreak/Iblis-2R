struct Target_0000000140A47F50;
struct Owner_0000000140A47F50
{
    void ReleaseResources(Target_0000000140A47F50* pTarget);   // 0x0000000140A47F50
};

struct sub_0000000140A5C810_Object
{
    char unk0x00[0x10];
    void* pValue;                   // +0x10
};

// 0x0000000140A5C810
void sub_0000000140A5C810(sub_0000000140A5C810_Object* pObject)
{
    ((Owner_0000000140A47F50*)pObject)->ReleaseResources((Target_0000000140A47F50*)pObject->pValue);
}

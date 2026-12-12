void* sub_0000000140667600(void* pOwner, const char* szName);   // 0x0000000140667600
void sub_0000000140D0FBB0(void* pObject);   // 0x0000000140D0FBB0
struct Object_0000000140CD1F80 { char pad0[0x1B0]; void* pAgeImage; void* pViolenceImage; };

// 0x0000000140CD1F80
void sub_0000000140CD1F80(Object_0000000140CD1F80* pObject)
{
    pObject->pAgeImage = sub_0000000140667600(pObject, "AgeDescriptorImage");
    pObject->pViolenceImage = sub_0000000140667600(pObject, "ViolenceDescriptorImage");
    sub_0000000140D0FBB0(pObject);
}

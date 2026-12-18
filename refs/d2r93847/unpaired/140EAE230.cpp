// Runs 0x14170CA80 on the members at +0x10 of the two objects with a zero-initialised int.

struct sub_0000000140EAE230_Object
{
    char _unk0x00[0x10];
    char tMember;                                    // +0x10
};

void sub_000000014170CA80(void* pMember1, void* pMember2, int* pValue);   // 0x000000014170CA80

// 0x0000000140EAE230
void sub_0000000140EAE230(void* pUnused1, void* pUnused2, sub_0000000140EAE230_Object* pObject1, sub_0000000140EAE230_Object* pObject2)
{
    int nValue = 0;
    sub_000000014170CA80(&pObject1->tMember, &pObject2->tMember, &nValue);
}

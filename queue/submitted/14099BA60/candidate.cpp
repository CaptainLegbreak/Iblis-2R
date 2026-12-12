// Calls sub_000000014088BA30 on the member at +0x10 with 0.

struct sub_000000014099BA60_Object
{
    char unk0x00[0x10];
    char aMember[1];                // +0x10
};

void sub_000000014088BA30(void* pMember, int nValue);   // 0x000000014088BA30

// 0x000000014099BA60
void sub_000000014099BA60(sub_000000014099BA60_Object* pObject)
{
    return sub_000000014088BA30(pObject->aMember, 0);
}

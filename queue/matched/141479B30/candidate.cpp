int sub_000000014144F570();   // 0x000000014144F570

struct sub_0000000141479B30_Object
{
    char unk0x00[0x291];    // +0x00
    unsigned char nActive;  // +0x291
};

// 0x0000000141479B30
int sub_0000000141479B30(sub_0000000141479B30_Object* pObject)
{
    if (pObject->nActive && sub_000000014144F570())
    {
        sub_000000014144F570();
    }
    return pObject->nActive != 0;
}

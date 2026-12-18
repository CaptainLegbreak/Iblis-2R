// Returns -1 when 0x14163FB10 fails, otherwise whether the count at +0x48 is non-zero. Written from the disassembly.

struct sub_000000014163FFC0_Object
{
    char _unk0x00[0x48];
    int nCount;                                      // +0x48
};

bool sub_000000014163FB10(sub_000000014163FFC0_Object* pObject);   // 0x000000014163FB10

// 0x000000014163FFC0
int sub_000000014163FFC0(sub_000000014163FFC0_Object* pObject)
{
    if (sub_000000014163FB10(pObject))
    {
        return pObject->nCount != 0;
    }

    return -1;
}

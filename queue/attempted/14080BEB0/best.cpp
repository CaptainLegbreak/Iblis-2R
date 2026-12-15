// Looks up the entry whose three-float key equals the given one; when found (and its index is not the invalid
// index), hands the entry's object and this object's second member to sub_0000000140817440 and returns true.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Entry_14080BEB0
{
    void* pObject;                          // 0x00
    float aKey[3];                          // 0x08
    char unk0x14[0x18 - 0x14];
};

struct Array_14080BEB0
{
    Entry_14080BEB0* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Owner_14080BEB0
{
    void* unk0x00;
    void* pTarget;                          // 0x08
};

void sub_0000000140817440(void* pObject, void* pTarget);   // 0x0000000140817440

// 0x000000014080BEB0
bool sub_000000014080BEB0(Owner_14080BEB0* pOwner, const float* pKey, const Array_14080BEB0* pArray)
{
    for (unsigned int i = 0; i < pArray->nCount; i++)
    {
        bool bEqual = true;
        for (unsigned int j = 0; j < 3; j++)
        {
            if (pKey[j] != pArray->pEntries[i].aKey[j])
            {
                bEqual = false;
                break;
            }
        }
        if (!bEqual)
            continue;
        if ((int)i == g_0000000141D38140)
            return false;
        sub_0000000140817440(pArray->pEntries[i].pObject, pOwner->pTarget);
        return true;
    }
    return false;
}

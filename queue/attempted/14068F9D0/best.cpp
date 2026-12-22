extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Owner_14068F9D0
{
    unsigned char aUnknown00[0x88];
    unsigned char tList[8];                 // 0x88

    void* FindOrCreate(void* pKey);
};

void* sub_000000014068FC60(Owner_14068F9D0* pOwner, void* pKey);   // 0x000000014068FC60
void* sub_000000014068EFF0(Owner_14068F9D0* pOwner, void* pKey);   // 0x000000014068EFF0
void sub_00000001402CA6E0(void* pList, void** ppEntry);   // 0x00000001402CA6E0

// Finds the entry for the key, or creates one and adds it to the list at +0x88.
// 0x000000014068F9D0
void* Owner_14068F9D0::FindOrCreate(void* pKey)
{
    if (pKey)
    {
        void* pEntry = sub_000000014068FC60(this, pKey);
        if (pEntry)
            return pEntry;
        void* pCreated = sub_000000014068EFF0(this, pKey);
        if (pCreated)
        {
            sub_00000001402CA6E0(tList, &pCreated);
            // non-original: compiler barrier, keeps the original order of the statements around it
            _ReadWriteBarrier();
            return pCreated;
        }
        return *(&pCreated);
    }
    return nullptr;
}

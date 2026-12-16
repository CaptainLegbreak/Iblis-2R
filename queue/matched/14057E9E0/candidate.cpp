struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Hash_14057E9E0
{
    unsigned long long nBuckets;            // 0x00
    char pad08[0x8];                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18
};

// Doubles the bucket count when the load factor goes over the limit; reports whether it did.
// 0x000000014057E9E0
bool sub_000000014057E9E0(Hash_14057E9E0* pHash)
{
    unsigned long long nBuckets = pHash->nBuckets;
    if ((float)pHash->nSize / (float)nBuckets > pHash->fMaxLoad)
    {
        sub_00000001400F9220((sub_000000014098D230_Object*)pHash, nBuckets * 2);
        return true;
    }
    return false;
}

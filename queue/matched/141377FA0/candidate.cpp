struct sub_0000000141377FA0_Ids
{
    unsigned int nHigh;
    unsigned int nLow;
};

struct sub_0000000141377FA0_Object
{
    unsigned char aUnknown00[0x50];
    unsigned char aMap50[8];
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void* sub_0000000141357F60(void* pMap, const unsigned long long* pKey);   // 0x0000000141357F60
// iblis: differs the same function, seen through the types this unit names
void* sub_0000000141356CD0(void* pEntry, const sub_0000000141377FA0_Ids* pIds);   // 0x0000000141356CD0

// 0x0000000141377FA0
void* sub_0000000141377FA0(sub_0000000141377FA0_Object* pObject, const sub_0000000141377FA0_Ids* pIds)
{
    unsigned long long nKey = (static_cast<unsigned long long>(pIds->nHigh) << 32) | pIds->nLow;
    return sub_0000000141356CD0(sub_0000000141357F60(pObject->aMap50, &nKey), pIds);
}

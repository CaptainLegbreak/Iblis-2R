struct sub_00000001412E9350_Ids
{
    unsigned int nHigh;
    unsigned int nLow;
};

struct sub_00000001412E9350_Object
{
    unsigned char aUnknown00[0x50];
    unsigned char aMap50[8];
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void* sub_00000001412CCA00(void* pMap, const unsigned long long* pKey);   // 0x00000001412CCA00
// iblis: differs the same function, seen through the types this unit names
void* sub_00000001412CB630(void* pEntry, const sub_00000001412E9350_Ids* pIds);   // 0x00000001412CB630

// 0x00000001412E9350
void* sub_00000001412E9350(sub_00000001412E9350_Object* pObject, const sub_00000001412E9350_Ids* pIds)
{
    unsigned long long nKey = (static_cast<unsigned long long>(pIds->nHigh) << 32) | pIds->nLow;
    return sub_00000001412CB630(sub_00000001412CCA00(pObject->aMap50, &nKey), pIds);
}

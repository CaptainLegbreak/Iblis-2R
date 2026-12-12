struct sub_00000001406678E0_TypeId
{
    unsigned long long nHash;
};

void* sub_00000001406678E0(void* pObject, const sub_00000001406678E0_TypeId& tType);   // 0x00000001406678E0
// iblis: differs the fallback takes the object and the type id on, as rcx and rdx reach it untouched here
void* sub_00000001401E6290(void* pObject, const sub_00000001406678E0_TypeId& tType);   // 0x00000001401E6290
void* sub_00000001401E6740(void* pObject, const sub_00000001406678E0_TypeId& tType);   // 0x00000001401E6740

// 0x00000001401E5430
void* sub_00000001401E5430(void* pObject, const sub_00000001406678E0_TypeId& tType)
{
    switch (tType.nHash)
    {
    case 0x4AE067C6248B6042:
        return sub_00000001401E6740(pObject, tType);

    case 0x848AC00BE8656082:
        return sub_00000001401E6290(pObject, tType);

    default:
        return sub_00000001406678E0(pObject, tType);
    }
}

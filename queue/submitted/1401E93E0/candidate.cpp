struct sub_00000001406678E0_TypeId
{
    unsigned long long nHash;
};

void* sub_00000001406678E0(void* pObject, const sub_00000001406678E0_TypeId& tType);   // 0x00000001406678E0
// iblis: differs the fallback takes the object and the type id on, as rcx and rdx reach it untouched here
void* sub_00000001401EAE40(void* pObject, const sub_00000001406678E0_TypeId& tType);   // 0x00000001401EAE40
void* sub_00000001401EB410(void* pObject, const sub_00000001406678E0_TypeId& tType);   // 0x00000001401EB410

// 0x00000001401E93E0
void* sub_00000001401E93E0(void* pObject, const sub_00000001406678E0_TypeId& tType)
{
    switch (tType.nHash)
    {
    case 0x4AE067C6248B6042:
        return sub_00000001401EB410(pObject, tType);

    case 0x89CA1B1C5996F44E:
        return sub_00000001401EAE40(pObject, tType);

    default:
        return sub_00000001406678E0(pObject, tType);
    }
}

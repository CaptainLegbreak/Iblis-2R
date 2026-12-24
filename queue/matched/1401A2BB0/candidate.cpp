struct sub_00000001405F7FA0_TypeId
{
    unsigned long long nHash;
};

void* sub_00000001405F7FA0(void* pObject, const sub_00000001405F7FA0_TypeId& tType);   // 0x00000001405F7FA0
// iblis: differs the fallback takes the object and the type id on, as rcx and rdx reach it untouched here
void* sub_00000001401A3A00(void* pObject, const sub_00000001405F7FA0_TypeId& tType);   // 0x00000001401A3A00
void* sub_00000001401A4050(void* pObject, const sub_00000001405F7FA0_TypeId& tType);   // 0x00000001401A4050

// 0x00000001401A2BB0
void* sub_00000001401A2BB0(void* pObject, const sub_00000001405F7FA0_TypeId& tType)
{
    switch (tType.nHash)
    {
    case 0x4AE067C6248B6042:
        return sub_00000001401A4050(pObject, tType);

    case 0x848AC00BE8656082:
        return sub_00000001401A3A00(pObject, tType);

    default:
        return sub_00000001405F7FA0(pObject, tType);
    }
}

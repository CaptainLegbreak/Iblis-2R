// True when the referenced 64-bit value has reached the one at +0x18.

struct sub_00000001414EDFC0_Object
{
    char unk0x00[0x18];
    unsigned long long nLimit;      // +0x18
};

// 0x00000001414EDFC0
bool sub_00000001414EDFC0(const sub_00000001414EDFC0_Object* pObject, const unsigned long long* pValue)
{
    return *pValue >= pObject->nLimit;
}

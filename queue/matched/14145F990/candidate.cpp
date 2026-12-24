// True when the referenced 64-bit value has reached the one at +0x18.

struct sub_000000014145F990_Object
{
    char unk0x00[0x18];
    unsigned long long nLimit;      // +0x18
};

// 0x000000014145F990
bool sub_000000014145F990(const sub_000000014145F990_Object* pObject, const unsigned long long* pValue)
{
    return *pValue >= pObject->nLimit;
}

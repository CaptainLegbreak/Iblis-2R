// Stores a 64-bit value read through the second argument at +0x18.

struct sub_000000014145F9A0_Object
{
    char unk0x00[0x18];
    void* pValue;                   // +0x18
};

// 0x000000014145F9A0
void sub_000000014145F9A0(sub_000000014145F9A0_Object* pObject, void* const& pValue)
{
    pObject->pValue = pValue;
}

// True when the byte the second argument points to equals the byte at +0x08.

struct sub_000000014145A350_Object
{
    char unk0x00[0x8];
    unsigned char nValue;           // +0x08
};

// 0x000000014145A350
bool sub_000000014145A350(const sub_000000014145A350_Object* pObject, const unsigned char* pValue)
{
    return *pValue == pObject->nValue;
}

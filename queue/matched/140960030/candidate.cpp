extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// Builds a small descriptor of kind 1 from the object's two type bytes.

struct Desc
{
    int nKind;
    unsigned char nType;
    unsigned char a5[7];
    unsigned char nSubType;
    unsigned char nD;
};

struct Owner
{
    unsigned char pad0[8];
    unsigned char nType;
    unsigned char nSubType;
    Desc Get();
};

// 0x0000000140960030
Desc Owner::Get()
{
    Desc desc;
    desc.nKind = 0;
    memset(&desc.nType, 0, 10);
    desc.nSubType = nSubType;
    desc.nKind = 1;
    desc.nType = nType;
    return desc;
}

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// Builds a small descriptor of kind 1 holding the owner's type byte.

struct Desc
{
    int nKind;
    unsigned char nType;
    unsigned char n5;
    unsigned char n6;
    unsigned char n7;
    int n8;
    unsigned short wC;
};

struct Info
{
    unsigned char pad0[0x6C];
    unsigned char nType;
};

struct Owner
{
    unsigned char pad0[0x1C8];
    Info* pInfo;
    Desc Get();
};

// 0x0000000140956190
Desc Owner::Get()
{
    Desc desc;
    memset(&desc.nType, 0, 10);
    desc.nKind = 1;
    desc.nType = pInfo->nType;
    return desc;
}

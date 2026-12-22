extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// A small descriptor: its kind and ten bytes that depend on it.
struct Desc_140988780
{
    int nKind;                              // 0x00
    unsigned char aData[0xA];               // 0x04

    Desc_140988780() : nKind(0) { memset(aData, 0, sizeof(aData)); }
};

struct Owner_140988780
{
    Desc_140988780 Get();
};

// Returns an empty descriptor.
// 0x0000000140988780
Desc_140988780 Owner_140988780::Get()
{
    return Desc_140988780();
}

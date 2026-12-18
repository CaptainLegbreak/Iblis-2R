// 0x0000000141945E30  (D2R-only)
// D2R-only: allocates and constructs a 0x280-byte object for the given owner (constructor 0x141946760).
// Written from the disassembly.

typedef unsigned long long size_t;

void* operator new(size_t nSize);   // 0x000000014123AFD0

struct Object141945E30
{
    unsigned char aData[0x280];

    Object141945E30(void* pOwner);   // 0x0000000141946760
};

// 0x0000000141945E30
Object141945E30* sub_0000000141945E30(void* pOwner)
{
    return new Object141945E30(pOwner);
}

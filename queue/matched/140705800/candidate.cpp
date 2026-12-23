struct String_140088E90;
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Pair_140705800
{
    float f0;
    float f4;
};

struct Object_140705800
{
    char inner00[0xB8];                     // 0x00, copied by 0x140088E90
    char innerB8[0x110 - 0xB8];             // 0xB8, copied by 0x140088E90
    Pair_140705800 pair110;                 // 0x110
    int n118;                               // 0x118
    int n11C;                               // 0x11C
    unsigned char b120;                     // 0x120
};

// Copy assignment: the two inner parts through 0x140088E90, then the plain fields.
// 0x0000000140705800
Object_140705800* sub_0000000140705800(Object_140705800* pThis, const Object_140705800* pOther)
{
    (reinterpret_cast<String_140088E90*>(pThis->inner00))->MoveFrom(*(String_140088E90*)(reinterpret_cast<String_140088E90*>(const_cast<char*>(pOther->inner00))));
    (reinterpret_cast<String_140088E90*>(pThis->innerB8))->MoveFrom(*(String_140088E90*)(reinterpret_cast<String_140088E90*>(const_cast<char*>(pOther->innerB8))));
    pThis->pair110 = pOther->pair110;
    pThis->n118 = pOther->n118;
    pThis->n11C = pOther->n11C;
    pThis->b120 = pOther->b120;
    return pThis;
}

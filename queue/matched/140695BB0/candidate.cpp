struct String_14007A040;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Pair_140695BB0
{
    float f0;
    float f4;
};

struct Object_140695BB0
{
    char inner00[0xB8];                     // 0x00, copied by 0x14007A040
    char innerB8[0x110 - 0xB8];             // 0xB8, copied by 0x14007A040
    Pair_140695BB0 pair110;                 // 0x110
    int n118;                               // 0x118
    int n11C;                               // 0x11C
    unsigned char b120;                     // 0x120
};

// Copy assignment: the two inner parts through 0x14007A040, then the plain fields.
// 0x0000000140695BB0
Object_140695BB0* sub_0000000140695BB0(Object_140695BB0* pThis, const Object_140695BB0* pOther)
{
    (reinterpret_cast<String_14007A040*>(pThis->inner00))->MoveFrom(*(String_14007A040*)(reinterpret_cast<String_14007A040*>(const_cast<char*>(pOther->inner00))));
    (reinterpret_cast<String_14007A040*>(pThis->innerB8))->MoveFrom(*(String_14007A040*)(reinterpret_cast<String_14007A040*>(const_cast<char*>(pOther->innerB8))));
    pThis->pair110 = pOther->pair110;
    pThis->n118 = pOther->n118;
    pThis->n11C = pOther->n11C;
    pThis->b120 = pOther->b120;
    return pThis;
}

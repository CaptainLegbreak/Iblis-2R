struct Object_1405A1CA0
{
    ~Object_1405A1CA0();   // 0x00000001405A1CA0
    char a[0x160];
};

struct Owner_14059E830
{
    char pad00[0x38];
    Object_1405A1CA0* pBegin;              // 0x38
    Object_1405A1CA0* pEnd;                // 0x40
};


// Clears a vector of 0x160-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014059E830
void sub_000000014059E830(Owner_14059E830* pOwner)
{
    Object_1405A1CA0* pEnd = pOwner->pEnd;
    for (Object_1405A1CA0* p = pOwner->pBegin; p != pEnd; ++p)
        p->~Object_1405A1CA0();
    pOwner->pEnd = pOwner->pBegin;
}

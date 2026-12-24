struct Object_140533370
{
    ~Object_140533370();   // 0x0000000140533370
    char a[0x160];
};

struct Owner_14052FF00
{
    char pad00[0x38];
    Object_140533370* pBegin;              // 0x38
    Object_140533370* pEnd;                // 0x40
};


// Clears a vector of 0x160-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014052FF00
void sub_000000014052FF00(Owner_14052FF00* pOwner)
{
    Object_140533370* pEnd = pOwner->pEnd;
    for (Object_140533370* p = pOwner->pBegin; p != pEnd; ++p)
        p->~Object_140533370();
    pOwner->pEnd = pOwner->pBegin;
}

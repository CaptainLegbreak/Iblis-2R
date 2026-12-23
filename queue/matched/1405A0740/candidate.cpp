struct Array_1404CA380
{
    char a[0x6B0];
};

struct Owner_1405A0740
{
    char pad00[0x38];
    Array_1404CA380* pBegin;              // 0x38
    Array_1404CA380* pEnd;                // 0x40
};

void sub_00000001405A2960(Array_1404CA380* pObject);   // 0x00000001405A2960

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x00000001405A0740
void sub_00000001405A0740(Owner_1405A0740* pOwner)
{
    Array_1404CA380* pEnd = pOwner->pEnd;
    for (Array_1404CA380* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001405A2960(p);
    pOwner->pEnd = pOwner->pBegin;
}

struct Array_14047DF50
{
    char a[0x6B0];
};

struct Owner_140531E10
{
    char pad00[0x38];
    Array_14047DF50* pBegin;              // 0x38
    Array_14047DF50* pEnd;                // 0x40
};

void sub_0000000140534030(Array_14047DF50* pObject);   // 0x0000000140534030

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x0000000140531E10
void sub_0000000140531E10(Owner_140531E10* pOwner)
{
    Array_14047DF50* pEnd = pOwner->pEnd;
    for (Array_14047DF50* p = pOwner->pBegin; p != pEnd; ++p)
        sub_0000000140534030(p);
    pOwner->pEnd = pOwner->pBegin;
}

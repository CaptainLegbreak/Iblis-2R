struct Element_14059E9C0
{
    char a[0x1E8];
};

struct Owner_14059E9C0
{
    char pad00[0x38];
    Element_14059E9C0* pBegin;              // 0x38
    Element_14059E9C0* pEnd;                // 0x40
};

void sub_00000001405A2080(Element_14059E9C0* pElement);   // 0x00000001405A2080
// iblis: differs the element destructor, seen here only through the element type

// Clears a vector of 0x1E8-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014059E9C0
void sub_000000014059E9C0(Owner_14059E9C0* pOwner)
{
    Element_14059E9C0* pEnd = pOwner->pEnd;
    for (Element_14059E9C0* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001405A2080(p);
    pOwner->pEnd = pOwner->pBegin;
}

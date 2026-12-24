struct Element_140530090
{
    char a[0x1E8];
};

struct Owner_140530090
{
    char pad00[0x38];
    Element_140530090* pBegin;              // 0x38
    Element_140530090* pEnd;                // 0x40
};

void sub_0000000140533750(Element_140530090* pElement);   // 0x0000000140533750
// iblis: differs the element destructor, seen here only through the element type

// Clears a vector of 0x1E8-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x0000000140530090
void sub_0000000140530090(Owner_140530090* pOwner)
{
    Element_140530090* pEnd = pOwner->pEnd;
    for (Element_140530090* p = pOwner->pBegin; p != pEnd; ++p)
        sub_0000000140533750(p);
    pOwner->pEnd = pOwner->pBegin;
}

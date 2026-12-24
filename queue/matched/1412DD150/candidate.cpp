struct Element_1412DD150
{
    char unk0x00[0x20];
};

struct Vector_1412DD150
{
    Element_1412DD150* pFirst;              // 0x00
    Element_1412DD150* pLast;               // 0x08
    Element_1412DD150* pEnd;                // 0x10
};

void sub_00000001412DD530(Element_1412DD150* pFirst, Element_1412DD150* pLast);   // 0x00000001412DD530
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// Destroys the elements and frees the storage, leaving the vector empty.
// 0x00000001412DD150
void sub_00000001412DD150(Vector_1412DD150* pVector)
{
    if (pVector->pFirst)
    {
        sub_00000001412DD530(pVector->pFirst, pVector->pLast);
        sub_0000000140752EC0(pVector->pFirst, (pVector->pEnd - pVector->pFirst) * sizeof(Element_1412DD150));
        pVector->pFirst = nullptr;
        pVector->pLast = nullptr;
        pVector->pEnd = nullptr;
    }
}

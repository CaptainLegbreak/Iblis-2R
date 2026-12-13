struct Element_14136BB10
{
    char unk0x00[0x20];
};

struct Vector_14136BB10
{
    Element_14136BB10* pFirst;              // 0x00
    Element_14136BB10* pLast;               // 0x08
    Element_14136BB10* pEnd;                // 0x10
};

void sub_000000014136BD90(Element_14136BB10* pFirst, Element_14136BB10* pLast);   // 0x000000014136BD90
void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// Destroys the elements and frees the storage, leaving the vector empty.
// 0x000000014136BB10
void sub_000000014136BB10(Vector_14136BB10* pVector)
{
    if (pVector->pFirst)
    {
        sub_000000014136BD90(pVector->pFirst, pVector->pLast);
        sub_00000001407C3A90(pVector->pFirst, (pVector->pEnd - pVector->pFirst) * sizeof(Element_14136BB10));
        pVector->pFirst = nullptr;
        pVector->pLast = nullptr;
        pVector->pEnd = nullptr;
    }
}

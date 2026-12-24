struct Array { unsigned char* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
void sub_000000014021F5A0(Array* self, unsigned long long required);   // 0x000000014021F5A0

struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670

// Appends one byte, growing the array when it is full; a value that lives inside the array is read again after
// the storage moves.
inline void PushBack_140B3F100(Array* pArray, const char& cValue)
{
    long long nIndex = reinterpret_cast<const unsigned char*>(&cValue) - pArray->data;
    if (pArray->size == pArray->capacity)
        sub_000000014021F5A0(pArray, pArray->capacity + 1);
    unsigned char* pEnd = pArray->data + pArray->size;
    if ((unsigned long long)nIndex < pArray->size)
        *pEnd = pArray->data[nIndex];
    else
        *pEnd = cValue;
    ++pArray->size;
}

// Lists the indices of the active channels (of the eight) into the array, which is emptied first.
// 0x0000000140B3F100
void sub_0000000140B3F100(Array* pList)
{
    pList->size = 0;
    for (char i = 0; i < 8; ++i)
    {
        if (g_0000000141C2D670[i].bActive)
            PushBack_140B3F100(pList, i);
    }
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx
struct Owner_140932D10;
void sub_0000000140932D10(Owner_140932D10* pOwner);   // 0x0000000140932D10
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20

struct Element_140943FD0
{
    char aHead[0x88];
    void* pBuffer;                 // 0x88
    char pad90[0x120 - 0x90];
    char aTail[0x210 - 0x120];       // 0x120
};

struct Owner_140943FD0
{
    char pad00[0x38];
    Element_140943FD0 aElements[1];       // 0x38
};

// Destroys elements nNewCount to nOldCount - 1: their two members and their buffer.
// 0x0000000140943FD0
void sub_0000000140943FD0(Owner_140943FD0* pOwner, int nNewCount, unsigned int nOldCount)
{
    Element_140943FD0* pEnd = &pOwner->aElements[nOldCount];
    for (long long i = (int)(nNewCount - nOldCount); i < 0; ++i)
    {
        Element_140943FD0* pElement = &pEnd[i];
        sub_0000000140932D10((Owner_140932D10*)pElement);
        sub_00000001407E9A20((RefArray_1407E9A20*)pElement->aTail);
        if (pElement->pBuffer)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pElement->pBuffer, 0);
            else
                sub_00000001407E3030(pElement->pBuffer, 0);
            pElement->pBuffer = 0;
        }
    }
}

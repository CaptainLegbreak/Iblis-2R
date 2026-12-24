typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx
struct Owner_1408C14A0;
void sub_00000001408C14A0(Owner_1408C14A0* pOwner);   // 0x00000001408C14A0
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900

struct Element_1408D26A0
{
    char aHead[0x88];
    void* pBuffer;                 // 0x88
    char pad90[0x120 - 0x90];
    char aTail[0x210 - 0x120];       // 0x120
};

struct Owner_1408D26A0
{
    char pad00[0x38];
    Element_1408D26A0 aElements[1];       // 0x38
};

// Destroys elements nNewCount to nOldCount - 1: their two members and their buffer.
// 0x00000001408D26A0
void sub_00000001408D26A0(Owner_1408D26A0* pOwner, int nNewCount, unsigned int nOldCount)
{
    Element_1408D26A0* pEnd = &pOwner->aElements[nOldCount];
    for (long long i = (int)(nNewCount - nOldCount); i < 0; ++i)
    {
        Element_1408D26A0* pElement = &pEnd[i];
        sub_00000001408C14A0((Owner_1408C14A0*)pElement);
        sub_0000000140778900((RefArray_140778900*)pElement->aTail);
        if (pElement->pBuffer)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pElement->pBuffer, 0);
            else
                sub_0000000140771F10(pElement->pBuffer, 0);
            pElement->pBuffer = 0;
        }
    }
}

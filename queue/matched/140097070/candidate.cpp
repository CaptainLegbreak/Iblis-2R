void* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the per-thread singleton in rax (lazy TLS init); 1405D9480 and 1405D9120 ignore the result
struct Owner_14080A1F0;
void sub_000000014080A1F0(Owner_14080A1F0* pThis, unsigned char nMode);   // 0x000000014080A1F0
extern const unsigned char g_000000014162E240[];   // 0x000000014162E240

// 0x0000000140097070
void sub_0000000140097070(void* pThis, const int* pIndex)
{
    int nIndex = *pIndex;
    void* pObject = sub_00000001407EA880();
    sub_000000014080A1F0((Owner_14080A1F0*)pObject, g_000000014162E240[nIndex]);
}

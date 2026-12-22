void* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the per-thread singleton in rax (lazy TLS init); 140648E30 and 140648AD0 ignore the result
struct Owner_14087B400;
void sub_000000014087B400(Owner_14087B400* pThis, unsigned char nMode);   // 0x000000014087B400
extern const unsigned char g_000000014171A598[];   // 0x000000014171A598

// 0x00000001400A7B80
void sub_00000001400A7B80(void* pThis, const int* pIndex)
{
    int nIndex = *pIndex;
    void* pObject = sub_000000014085BA30();
    sub_000000014087B400((Owner_14087B400*)pObject, g_000000014171A598[nIndex]);
}

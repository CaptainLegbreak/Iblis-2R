
struct Entry_14080B640 { void* pObject; unsigned char aKey[8]; };
struct Array_14080B640 { Entry_14080B640* pData; unsigned int nCount; };
struct Holder_14080B640 { void* p00; void* pTarget; };

bool sub_00000001407E5650(void* pFirst, void* pSecond);   // 0x00000001407E5650
void sub_0000000140817440(void* pObject, void* pTarget);   // 0x0000000140817440
extern int g_0000000141D38140;   // 0x0000000141D38140

// 0x000000014080B640
bool sub_000000014080B640(Holder_14080B640* pHolder, void* pKey, Array_14080B640* pArray)
{
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        if (sub_00000001407E5650(pArray->pData[i].aKey, pKey))
        {
            if (i == (unsigned int)g_0000000141D38140)
                return false;
            sub_0000000140817440(pArray->pData[i].pObject, pHolder->pTarget);
            return true;
        }
    }
    return false;
}

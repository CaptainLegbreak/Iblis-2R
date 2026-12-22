// iblis: std:c++17
struct Record_1401B7560;
struct Room_140076480;
struct Unit_140076480;
Record_1401B7560 * sub_000000014006CD90(unsigned char, int);   // 0x000000014006CD90
Room_140076480 * sub_0000000140076480(Unit_140076480 *);   // 0x0000000140076480
char sub_0000000140296EC0(unsigned char, int *, void *, void *, int);   // 0x0000000140296EC0
long long sub_00000001401BD070(int *, int, int);   // 0x00000001401BD070
void sub_0000000140143630(int *, int);   // 0x0000000140143630

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x00000001401FF960
long long sub_00000001401FF960(int *pObject, int nArg2, int nArg3)
{
    char cValue1;
    void* pValue1;
    void* pValue2;
    long long nValue1;
    unsigned char nValue2;

    if (pObject == nullptr)
    {
        nValue2 = 0;
    }
    else
    {
        nValue2 = *(unsigned char *)((long long)pObject + 0x1bd);
    }
    pValue1 = sub_000000014006CD90(nValue2, nArg2);
    if (pValue1 != nullptr)
    {
        pValue2 = sub_0000000140076480((Unit_140076480 *)pObject);
        if (pValue2 != nullptr)
        {
            cValue1 = sub_0000000140296EC0(nValue2, pObject, pValue2, pValue1, 1);
            if (cValue1 != 0)
            {
                nValue1 = sub_00000001401BD070(pObject, nArg2, nArg3);
                return nValue1;
            }
        }
        if (pObject == nullptr || *pObject != 1)
        {
            sub_0000000140143630(pObject, 0x14);
        }
    }
    return 0;
}

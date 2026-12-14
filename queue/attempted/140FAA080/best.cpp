extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_000000014061D0E0(void* pThis, int nValue);   // 0x000000014061D0E0

struct Entry_0000000140FAA080
{
    float fA;
    float fB;
    int nC;
};
extern Entry_0000000140FAA080 g_0000000141D269A0[];   // 0x0000000141D269A0
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Object_0000000140FAA080
{
    unsigned char aData[0x70];
    unsigned char aSub[8];   // 0x70
    int nState;   // 0x78
    int nIndex;   // 0x7C
    Entry_0000000140FAA080 tEntry;   // 0x80
    float aA[4];   // 0x8C
    float aB[4];   // 0x9C
    float aC[4];   // 0xAC
    float fScale;   // 0xBC
};

// 0x0000000140FAA080
void sub_0000000140FAA080(Object_0000000140FAA080* pObject)
{
    sub_000000014061D0E0(pObject->aSub, 0);
    int nIndex = g_0000000141F64F2C;
    pObject->nIndex = nIndex;
    pObject->nState = 0;
    pObject->tEntry = g_0000000141D269A0[nIndex];
    memset(pObject->aA, 0, 16);
    memset(pObject->aC, 0, 16);
    pObject->fScale = 1.0f;
    memset(pObject->aB, 0, 16);
}

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct SharedRef_0000000140614050;
struct Shared_0000000140614050;
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pObject);   // 0x000000014061D0E0

struct Entry_0000000140FAA080
{
    float fA;
    float fB;
    int nC;
};
extern Entry_0000000140FAA080 g_0000000141D269A0[];   // 0x0000000141D269A0
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Vec4 { float x, y, z, w; Vec4() {} Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} };
struct Object_0000000140FAA080
{
    unsigned char aData[0x70];
    unsigned char aSub[8];   // 0x70
    int nState;   // 0x78
    int nIndex;   // 0x7C
    Entry_0000000140FAA080 tEntry;   // 0x80
    Vec4 aA;   // 0x8C
    Vec4 aB;   // 0x9C
    Vec4 aC;   // 0xAC
};

// 0x0000000140FAA080
void sub_0000000140FAA080(Object_0000000140FAA080* pObject)
{
    sub_000000014061D0E0((SharedRef_0000000140614050*)pObject->aSub, nullptr);
    int nIndex = g_0000000141F64F2C;
    pObject->nIndex = nIndex;
    pObject->nState = 0;
    pObject->tEntry = g_0000000141D269A0[nIndex];
    pObject->aA = Vec4(0, 0, 0, 0);
    pObject->aB = Vec4(0, 0, 0, 0);
    pObject->aC = Vec4(0, 0, 0, 0);
    *((float*)&pObject->aC + 4) = 1.0f;
}

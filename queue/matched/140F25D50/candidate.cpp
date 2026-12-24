extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct SharedRef_00000001405A5060;
struct Shared_00000001405A5060;
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pObject);   // 0x00000001405AD780

struct Entry_0000000140F25D50
{
    float fA;
    float fB;
    int nC;
};
extern Entry_0000000140F25D50 g_0000000141C37780[];   // 0x0000000141C37780
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Vec4 { float x, y, z, w; Vec4() {} Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} };
struct Object_0000000140F25D50
{
    unsigned char aData[0x70];
    unsigned char aSub[8];   // 0x70
    int nState;   // 0x78
    int nIndex;   // 0x7C
    Entry_0000000140F25D50 tEntry;   // 0x80
    Vec4 aA;   // 0x8C
    Vec4 aB;   // 0x9C
    Vec4 aC;   // 0xAC
};

// 0x0000000140F25D50
void sub_0000000140F25D50(Object_0000000140F25D50* pObject)
{
    sub_00000001405AD780((SharedRef_00000001405A5060*)pObject->aSub, nullptr);
    int nIndex = g_0000000141E75CBC;
    pObject->nIndex = nIndex;
    pObject->nState = 0;
    pObject->tEntry = g_0000000141C37780[nIndex];
    pObject->aA = Vec4(0, 0, 0, 0);
    pObject->aB = Vec4(0, 0, 0, 0);
    pObject->aC = Vec4(0, 0, 0, 0);
    *((float*)&pObject->aC + 4) = 1.0f;
}

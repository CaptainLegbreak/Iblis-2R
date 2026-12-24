extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)
struct Desc_140F46D30
{
    void* pItems;
    int nCount;
    int nType;
};

struct Store_140F46D30
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

struct Owner_140F46D30
{
    unsigned char aUnknown00[0x20];
    Store_140F46D30* pStore;
};

struct Row_140F46BC0
{
    float x;
    float y;
    float z;
    float w;
};

struct Vector_140F46BC0
{
    float a[3];

    Vector_140F46BC0(float fX, float fY, float fZ) { a[0] = fX; a[1] = fY; a[2] = fZ; }
};

void sub_00000001407949C0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x00000001407949C0
struct sub_0000000140F7F840_Row{int nValue,nUnused04,nUnused08;};
extern sub_0000000140F7F840_Row g_0000000141C37830[]; // 0x0000000141C37830
namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// Returns the signed component selected by one of six axis directions, or 1 for an unknown direction.
// 0x0000000140E84570
__declspec(noinline) int sub_0000000140E84570(int axis,int index)
{
    sub_0000000140F7F840_Row v=g_0000000141C37830[index];int result=1;switch(axis){case 0:return -v.nValue;case 1:return v.nValue;case 2:return -v.nUnused04;case 3:return v.nUnused04;case 4:return v.nUnused08;case 5:result=-v.nUnused08;break;default:break;}return result;
}
}
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

// Fills a type-12 item list from the store's row for the given axis: the row picked by the signed axis code's
// magnitude, scaled by its sign.
// 0x0000000140F46BC0
bool sub_0000000140F46BC0(Owner_140F46D30* pOwner, Desc_140F46D30* pDesc, int nAxis)
{
    void* pItems = pDesc->pItems;
    if (pItems)
    {
        int nCount = pDesc->nCount;
        if (nCount && pDesc->nType == 12)
        {
            int nCode = sub_0000000140E84570(nAxis, g_0000000141E75CBC);
            unsigned int nRow = abs(nCode) - 1;
            int nSign = (nCode >> 31 & -2) + 1;
            Store_140F46D30* pStore = pOwner->pStore ? pOwner->pStore : &g_0000000141FA2680;
            const Row_140F46BC0* pRow = &((const Row_140F46BC0*)pStore)[nRow];
            float fSign = (float)nSign;
            sub_00000001407949C0((unsigned int*)pItems, (const unsigned int*)(&Vector_140F46BC0(fSign * pRow->x, fSign * pRow->y, fSign * pRow->z)), nCount);
            return true;
        }
    }
    return false;
}

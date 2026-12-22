struct Object_1413A3390;
struct Desc_1413A3390
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Desc_1413A3390() : nStride(8), pSecond(0) {
pFirst = 0;
fScale = 1.0f;}
};
void sub_00000001413A3200(Object_1413A3390* pObject, int nKind, Desc_1413A3390* pDesc);   // 0x00000001413A3200
void sub_0000000140095510(Desc_1413A3390* pDesc);   // 0x0000000140095510
// iblis: differs only the first argument is used here
struct Range_1413A3400;
void sub_00000001413A3400(Object_1413A3390* pObject, Range_1413A3400* pRange);   // 0x00000001413A3400

// 0x00000001413A3390
void sub_00000001413A3390(Object_1413A3390* pObject, void* pArg, int nKind)
{
    {
        Desc_1413A3390 desc;
        sub_00000001413A3200(pObject, nKind, &desc);
        sub_0000000140095510(&desc);
    }
    sub_00000001413A3400(pObject, (Range_1413A3400*)pArg);
}

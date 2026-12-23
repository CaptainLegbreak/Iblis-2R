struct Stream_1413A34F0;
struct Map_1413A3200
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Map_1413A3200() : nStride(8), pSecond(0) {
pFirst = 0;
fScale = 1.0f;}
};
struct Stream_1413A34F0
{
    void SendHeaders(int nStatus, Map_1413A3200* pHeaders);   // 0x00000001413A3200
};
void sub_0000000140095510(Map_1413A3200* pDesc);   // 0x0000000140095510
// iblis: differs only the first argument is used here
struct Range_1413A3400;
void sub_00000001413A3400(Stream_1413A34F0* pObject, Range_1413A3400* pRange);   // 0x00000001413A3400

// 0x00000001413A3390
void sub_00000001413A3390(Stream_1413A34F0* pObject, void* pArg, int nKind)
{
    {
        Map_1413A3200 desc;
        pObject->SendHeaders(nKind, &desc);
        sub_0000000140095510(&desc);
    }
    sub_00000001413A3400(pObject, (Range_1413A3400*)pArg);
}

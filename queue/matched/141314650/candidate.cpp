struct Stream_1413147B0;
struct Map_1413144C0
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Map_1413144C0() : nStride(8), pSecond(0) {
pFirst = 0;
fScale = 1.0f;}
};
struct Stream_1413147B0
{
    void SendHeaders(int nStatus, Map_1413144C0* pHeaders);   // 0x00000001413144C0
};
void sub_0000000140084B00(Map_1413144C0* pDesc);   // 0x0000000140084B00
// iblis: differs only the first argument is used here
struct Range_1413146C0;
void sub_00000001413146C0(Stream_1413147B0* pObject, Range_1413146C0* pRange);   // 0x00000001413146C0

// 0x0000000141314650
void sub_0000000141314650(Stream_1413147B0* pObject, void* pArg, int nKind)
{
    {
        Map_1413144C0 desc;
        pObject->SendHeaders(nKind, &desc);
        sub_0000000140084B00(&desc);
    }
    sub_00000001413146C0(pObject, (Range_1413146C0*)pArg);
}

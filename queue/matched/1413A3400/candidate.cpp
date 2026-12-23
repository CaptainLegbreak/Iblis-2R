struct Stream_1413A34F0
{
    char _unk0x00[0x20];
    bool bReady;                            // 0x20
};

// A hash table's settings: bucket count 8, no buckets yet, max load factor 1.
struct Desc_1413A3390
{
    long long nStride;
    void* pFirst;
    void* pSecond;
    float fScale;

    Desc_1413A3390() { fScale = 1.0f; pSecond = 0; pFirst = 0; nStride = 8; }
};

struct Range_1413A3400
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
};

void SendHeaders(Stream_1413A34F0* pObject, int nKind, Desc_1413A3390* pDesc);   // 0x00000001413A3200
void sub_0000000140095510(Desc_1413A3390* pDesc);   // 0x0000000140095510
// iblis: differs the hash table's destructor: only the table is passed here
void sub_00000001413A34F0(Stream_1413A34F0* pThis, const char* pText, unsigned long long nLength);   // 0x00000001413A34F0

// Sets the object up with kind 0xC8 on first use, then adds the range.
// 0x00000001413A3400
void sub_00000001413A3400(Stream_1413A34F0* pObject, Range_1413A3400* pRange)
{
    if (!pObject->bReady)
    {
        Desc_1413A3390 desc;
        SendHeaders(pObject, 0xC8, &desc);
        sub_0000000140095510(&desc);
    }
    sub_00000001413A34F0(pObject, (const char*)pRange->pBegin, (unsigned long long)pRange->pEnd);
}

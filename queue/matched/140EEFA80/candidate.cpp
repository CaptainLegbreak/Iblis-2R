struct Element_0000000140EEFA80
{
    char pad0x00[0x10];
};

struct Buffer_0000000140EEFA80
{
    Element_0000000140EEFA80* pData;        // 0x00
    unsigned long long nCapacity;           // 0x08
};

struct Span_0000000140EEFA80
{
    Element_0000000140EEFA80* pData;        // 0x00
    unsigned int nCount;                    // 0x08

    Span_0000000140EEFA80(Element_0000000140EEFA80* pFirst, unsigned int nSize) : pData(pFirst), nCount(nSize) {}
};

struct Request_0000000140EEFA80
{
    char pad0x00[0x70];
    unsigned int nFrame;                    // 0x70
    unsigned int nFirst;                    // 0x74
    unsigned int nCount;                    // 0x78
};

struct System_0000000140EEFA80;

void sub_0000000140F32330(System_0000000140EEFA80* pThis, unsigned int nFirst, unsigned int nCount, const Span_0000000140EEFA80& span);   // 0x0000000140F32330
void sub_0000000140EEFDE0(Element_0000000140EEFA80* pFirst, Element_0000000140EEFA80* pLast, Element_0000000140EEFA80* pPrevious);   // 0x0000000140EEFDE0

struct System_0000000140EEFA80
{
    char pad0x00[0x98];
    unsigned char storage[0x20];            // 0x98

    Buffer_0000000140EEFA80* Buffers()
    {
        return (Buffer_0000000140EEFA80*)((unsigned long long)storage & ~7ull);
    }

    void Update(Request_0000000140EEFA80* pRequest);
};

// Fills this frame's slice of the double buffer, then compares it with the previous frame's slice.
// 0x0000000140EEFA80
void System_0000000140EEFA80::Update(Request_0000000140EEFA80* pRequest)
{
    unsigned int nFirst = pRequest->nFirst;
    Element_0000000140EEFA80* pCurrent = Buffers()[pRequest->nFrame & 1].pData + nFirst;
    unsigned int nCount = pRequest->nCount;
    Element_0000000140EEFA80* pPrevious = Buffers()[(pRequest->nFrame - 1) & 1].pData + nFirst;

    sub_0000000140F32330(this, nFirst, nCount, Span_0000000140EEFA80(pCurrent, nCount));
    sub_0000000140EEFDE0(pCurrent, (Element_0000000140EEFA80*)((char*)pCurrent + (unsigned int)(nCount * sizeof(Element_0000000140EEFA80))), pPrevious);
}

// Queues the selection's range when the edit is a replacement, then asks the text service about the whole selection
// (or each queued range) and formats the document id as hex when it answers yes. Returns false while inactive or busy.
struct IAllocator_140AB7FF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Element_140AB7FF0
{
    char unk0x00[0x08];
};
struct Array_140AB7FF0
{
    IAllocator_140AB7FF0* pAllocator;       // 0x00
    Element_140AB7FF0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
void sub_0000000140AB7FF0(Array_140AB7FF0* pArray, unsigned int nMinCapacity);   // 0x0000000140AB7FF0
long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10

struct Range_140ADBE10
{
    int nStart;                             // 0x00
    int nLength;                            // 0x04
};

struct Ranges_140ADBE10
{
    IAllocator_140AB7FF0* pAllocator;       // 0x00
    Range_140ADBE10* pData;                 // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    __forceinline void Push(const Range_140ADBE10& tRange)
    {
        if (nSize == nCapacity)
            sub_0000000140AB7FF0((Array_140AB7FF0*)this, nSize + 1);
        pData[nSize] = tRange;
        ++nSize;
    }
};

struct Guid_140ADBE10
{
    unsigned char aBytes[0x10];             // 0x00
};

class TextService_140ADBE10
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual bool CheckAll(const Guid_140ADBE10* pId);                       // 0x78
    virtual bool CheckRange(const Guid_140ADBE10* pId, long long nStart, unsigned int nLength);   // 0x80
};

struct Host_140ADBE10
{
    char aUnknown000[0x9F8];                // 0x000
    TextService_140ADBE10* pService;        // 0x9F8
};

struct Edit_140ADBE10
{
    char aUnknown000[0x18];                 // 0x000
    Ranges_140ADBE10 tRanges;               // 0x018
    char aUnknown030[0xC0];                 // 0x030
    Host_140ADBE10* pHost;                  // 0x0F0
    Guid_140ADBE10 tId;                     // 0x0F8
    char aUnknown108[4];                    // 0x108
    Range_140ADBE10 tSelection;             // 0x10C
    char aUnknown114[0x2C];                 // 0x114
    int nMode;                              // 0x140
    char aUnknown144[0x24];                 // 0x144
    bool bSkipCheck;                        // 0x168
    char aUnknown169[7];                    // 0x169
    int nAnchor;                            // 0x170
    unsigned char nKind;                    // 0x174
    bool bActive;                           // 0x175
    char aUnknown176[2];                    // 0x176
    unsigned int nBusy;                     // 0x178
};

// 0x0000000140ADBE10
bool sub_0000000140ADBE10(Edit_140ADBE10* pEdit)
{
    if (!pEdit->bActive || pEdit->nBusy > 0)
        return false;
    if (pEdit->nKind == 0xE)
    {
        if (pEdit->nMode == 6)
        {
            Range_140ADBE10 tRange = { pEdit->nAnchor, pEdit->tSelection.nLength + pEdit->tSelection.nStart - pEdit->nAnchor };
            pEdit->tRanges.Push(tRange);
        }
        else
        {
            pEdit->tRanges.Push(pEdit->tSelection);
        }
    }
    if (!pEdit->bSkipCheck && pEdit->tRanges.nSize != 0)
    {
        if (pEdit->nMode != 6)
        {
            if (pEdit->pHost->pService->CheckAll(&pEdit->tId))
            {
                char szId[0x21];
                sub_0000000140B4BD10(szId, sizeof(szId), pEdit->tId.aBytes, sizeof(pEdit->tId.aBytes));
            }
        }
        else
        {
            for (Range_140ADBE10* p = pEdit->tRanges.pData, *pEnd = p + pEdit->tRanges.nSize; p != pEnd; ++p)
            {
                if (pEdit->pHost->pService->CheckRange(&pEdit->tId, (unsigned int)p->nStart, p->nLength))
                {
                    char szId[0x21];
                    sub_0000000140B4BD10(szId, sizeof(szId), pEdit->tId.aBytes, sizeof(pEdit->tId.aBytes));
                }
            }
        }
    }
    return true;
}

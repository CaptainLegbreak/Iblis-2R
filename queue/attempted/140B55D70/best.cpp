// Queues the selection's range when the edit is a replacement, then asks the text service about the whole selection
// (or each queued range) and formats the document id as hex when it answers yes. Returns false while inactive or busy.
struct IAllocator_140B31FB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Element_140B31FB0
{
    char unk0x00[0x08];
};
struct Array_140B31FB0
{
    IAllocator_140B31FB0* pAllocator;       // 0x00
    Element_140B31FB0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
void sub_0000000140B31FB0(Array_140B31FB0* pArray, unsigned int nMinCapacity);   // 0x0000000140B31FB0
long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140BC60B0

struct Range_140B55D70
{
    int nStart;                             // 0x00
    int nLength;                            // 0x04
};

struct Ranges_140B55D70
{
    IAllocator_140B31FB0* pAllocator;       // 0x00
    Range_140B55D70* pData;                 // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    __forceinline void Push(const Range_140B55D70& tRange)
    {
        if (nSize == nCapacity)
            sub_0000000140B31FB0((Array_140B31FB0*)this, nSize + 1);
        pData[nSize] = tRange;
        ++nSize;
    }
};

struct Guid_140B55D70
{
    unsigned char aBytes[0x10];             // 0x00
};

class TextService_140B55D70
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual bool CheckAll(const Guid_140B55D70* pId);                       // 0x78
    virtual bool CheckRange(const Guid_140B55D70* pId, int nStart, int nLength);   // 0x80
};

struct Host_140B55D70
{
    char aUnknown000[0x9F8];                // 0x000
    TextService_140B55D70* pService;        // 0x9F8
};

struct Edit_140B55D70
{
    char aUnknown000[0x18];                 // 0x000
    Ranges_140B55D70 tRanges;               // 0x018
    char aUnknown030[0xC0];                 // 0x030
    Host_140B55D70* pHost;                  // 0x0F0
    Guid_140B55D70 tId;                     // 0x0F8
    char aUnknown108[4];                    // 0x108
    Range_140B55D70 tSelection;             // 0x10C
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

// 0x0000000140B55D70
bool sub_0000000140B55D70(Edit_140B55D70* pEdit)
{
    if (!pEdit->bActive || pEdit->nBusy > 0)
        return false;
    if (pEdit->nKind == 0xE)
    {
        if (pEdit->nMode == 6)
        {
            Range_140B55D70 tRange = { pEdit->nAnchor, pEdit->tSelection.nLength + pEdit->tSelection.nStart - pEdit->nAnchor };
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
                sub_0000000140BC60B0(szId, sizeof(szId), pEdit->tId.aBytes, sizeof(pEdit->tId.aBytes));
            }
        }
        else
        {
            for (Range_140B55D70* p = pEdit->tRanges.pData, *pEnd = p + pEdit->tRanges.nSize; p != pEnd; ++p)
            {
                if (pEdit->pHost->pService->CheckRange(&pEdit->tId, p->nStart, p->nLength))
                {
                    char szId[0x21];
                    sub_0000000140BC60B0(szId, sizeof(szId), pEdit->tId.aBytes, sizeof(pEdit->tId.aBytes));
                }
            }
        }
    }
    return true;
}

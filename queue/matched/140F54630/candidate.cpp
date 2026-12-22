#include <intrin.h>
struct StringView_140F54630
{
    const char* pData;
    unsigned int nLength;
    StringView_140F54630(const char* p, unsigned int n) : pData(p), nLength(n) {}
};

struct SmallString_140F54630
{
    unsigned int nInfo;             // bit 31: heap
    unsigned int nPad;
    union {
        char* pHeap;
        char aBuffer[0x48];
    };

    void Assign(StringView_140F54630* pView);   // 0x00000001407EE3F0
    unsigned int Length() const { return nInfo & 0x7FFFFFFF; }
    const char* Data() const
    {
        if (static_cast<int>(nInfo) < 0)
            return pHeap;
        return reinterpret_cast<const char*>((reinterpret_cast<unsigned long long>(this) + 15) & ~7ull);
    }
    SmallString_140F54630(const SmallString_140F54630& tOther) : nInfo(0)
    {
        unsigned int nLength = tOther.Length();
        StringView_140F54630 tView(tOther.Data(), nLength);
        Assign(&tView);
    }
};

struct Shared_140F54630
{
    char unk0x00[8];
    volatile long nRefs;            // 0x08
};

struct Record_140F54630
{
    int n00;                                // 0x00
    SmallString_140F54630 tFirst;           // 0x08
    SmallString_140F54630 tSecond;          // 0x58
    int nA8;                                // 0xA8
    int nAC;                                // 0xAC
    int nB0;                                // 0xB0
    unsigned long long qB8;                 // 0xB8
    Shared_140F54630* pShared;              // 0xC0

    Record_140F54630(const Record_140F54630& tOther);
};

// 0x140F54630
Record_140F54630::Record_140F54630(const Record_140F54630& tOther)
    : n00(tOther.n00), tFirst(tOther.tFirst), tSecond(tOther.tSecond), nA8(tOther.nA8), nAC(tOther.nAC), nB0(tOther.nB0),
      qB8(tOther.qB8), pShared(tOther.pShared)
{
    if (pShared)
        _InterlockedIncrement(&pShared->nRefs);
}

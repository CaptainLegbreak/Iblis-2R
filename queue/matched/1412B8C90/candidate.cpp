#include <atomic>

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A shared control block: the strong count sits after the vtable.
struct Control_1412B8C90
{
    virtual void Slot0();
    std::atomic<long> nStrong;   // 0x08
};

// An optional string: the string and a has-value flag.
struct OptionalString_1412B8C90
{
    String_1400357E0 sValue;   // 0x00
    bool bHasValue;            // 0x28

    void CopyFrom(const OptionalString_1412B8C90& other)
    {
        bHasValue = other.bHasValue;
        if (bHasValue)
            sub_000000014005CDB0(&sValue, other.sValue.pData, other.sValue.nSize);
    }
};

// A record with a name, a weakly held object, a value and two optional fields.
struct Record_1412B8C90
{
    String_1400357E0 sName;          // 0x00
    void* pObject;                   // 0x28
    Control_1412B8C90* pControl;     // 0x30
    int nValue;                      // 0x38
    OptionalString_1412B8C90 oOptional;   // 0x40
    long long nOptional;             // 0x70
    bool bHasOptionalValue;          // 0x78
};

// Copy-constructs the record. The held object is locked: if its strong count has already dropped to zero
// the copy keeps the control block but no object.
// 0x00000001412B8C90
Record_1412B8C90* sub_00000001412B8C90(Record_1412B8C90* pThis, const Record_1412B8C90* pOther)
{
    sub_000000014005CDB0(&pThis->sName, pOther->sName.pData, pOther->sName.nSize);
    pThis->pObject = pOther->pObject;
    Control_1412B8C90* pControl = pOther->pControl;
    pThis->pControl = pControl;
    if (pControl)
    {
        long nCount = pControl->nStrong.load();
        if (nCount)
        {
            do
            {
                if (pControl->nStrong.compare_exchange_strong(nCount, nCount + 1))
                    goto Locked;
            } while (nCount);
        }
        pThis->pObject = nullptr;
    }
Locked:
    pThis->nValue = pOther->nValue;
    pThis->oOptional.CopyFrom(pOther->oOptional);
    pThis->bHasOptionalValue = pOther->bHasOptionalValue;
    if (pThis->bHasOptionalValue)
        pThis->nOptional = pOther->nOptional;
    return pThis;
}

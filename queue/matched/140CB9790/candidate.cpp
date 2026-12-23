
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String_140088E90& tOther);
    __forceinline String_140088E90& Take(String_140088E90&& t) { MoveFrom(t); return *this; }
};

// Move assignment: a string in its own buffer is copied; otherwise its heap buffer is taken over (after freeing this
// one's) and the source is left empty in its own buffer.
// 0x0000000140088E90
__declspec(noinline) void String_140088E90::MoveFrom(String_140088E90& tOther)
{
    if (!tOther.bLocal)
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = tOther.pData;
        bLocal = 0;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = tOther.aBuffer;
        tOther.nSize = 0;
        tOther.nCapacity = 15;
        tOther.bLocal = 1;
        tOther.pData[0] = 0;
    }
    else
        ((String_140035890*)this)->assign(tOther.pData, tOther.nSize);
}

// 0x0000000140CB9790  sets up a skill panel entry: ids and level, the skill's values, its description and its rectangle

struct Record_140078600
{
    char pad00[7];
    unsigned char nKind;                    // 0x07
};
Record_140078600* sub_0000000140078600(unsigned char nType, int nId);   // 0x0000000140078600

struct Record_1401B7560
{
    char pad000[0x214];
    short nValue_214;                       // 0x214
};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90

struct Source_140CB9790
{
    char pad000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};

struct Rect_140CB9790
{
    int a[4];
};

inline int GetRequired(unsigned char v, int n) { Record_1401B7560* p = sub_000000014006CD90(v, n); return p ? p->nValue_214 : 0; }
struct Entry_140CB9790
{
    char pad000[0x5E8];
    int nKind;                              // 0x5E8
    char pad5EC[8];
    Rect_140CB9790 tRect;                   // 0x5F4
    char pad604[0x698 - 0x604];
    String_140088E90 tText;                 // 0x698
    char pad6C0[0x918 - 0x6C0];
    Rect_140CB9790 tShort;                  // 0x918
    Rect_140CB9790 tLong;                   // 0x928
    char pad938[0x960 - 0x938];
    int nSkill;                             // 0x960
    int nSecond;                            // 0x964
    int nLevel;                             // 0x968
    int nRequired;                          // 0x96C

    void Set(Source_140CB9790* pSource, int nSkillId, int nSecondId, int nLevelValue);
    String_140088E90 sub_0000000140CB98B0(Source_140CB9790* pSource);   // 0x0000000140CB98B0
    __forceinline String_140088E90 GetText(Source_140CB9790* const& p) { return sub_0000000140CB98B0(p); }
    __forceinline void SetKind(int k, int r) { nRequired = r; nKind = k; }
    __forceinline void Assign(String_140088E90&& t) { tText.MoveFrom(t); }
};

// 0x0000000140CB9790
void Entry_140CB9790::Set(Source_140CB9790* pSource, int nSkillId, int nSecondId, int nLevelValue)
{
    nLevel = nLevelValue;
    nSkill = nSkillId;
    nSecond = nSecondId;
    unsigned char nVersion = !pSource ? 0 : pSource->nVersion;
    Record_140078600* pRecord = sub_0000000140078600(nVersion, nSkillId);
    if (!pRecord)
        return;
    int nRecordKind = pRecord->nKind;
    Record_1401B7560* pSkill = sub_000000014006CD90(nVersion, nSkill);
    if (pSkill) nRequired = pSkill->nValue_214; else nRequired = 0;
    nKind = nRecordKind;
    { tText.Take(sub_0000000140CB98B0(pSource)); }
    if (nLevel < nRequired)
        tRect = tLong;
    else
        tRect = tShort;
}

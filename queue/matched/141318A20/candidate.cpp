#include "D2R/Allocator.h"

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct Text_141318A20;
struct Holder_14130A520
{
    void* pCode;                            // 0x00
    void* pExtra;                           // 0x08

    Holder_14130A520(const Text_141318A20& tText);
};
bool sub_000000014130A520(Holder_14130A520* pThis, const void* pData, int nSize);   // 0x000000014130A520
void* sub_00000001412620A0(const void* pCode, int nOptions, const char** ppError);   // 0x00000001412620A0

struct View_141318A20
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};

inline Holder_14130A520::Holder_14130A520(const Text_141318A20& tText)
    : pCode(nullptr), pExtra(nullptr)
{
    sub_000000014130A520(this, *(const char**)&tText, 0);
    const char* pError;
    pExtra = sub_00000001412620A0(pCode, 0, &pError);
}

struct Text_141318A20
{
    const char* pText;                      // 0x00
    char unk0x08[0x20];

    Text_141318A20(const View_141318A20& tView)
    {
        sub_000000014005CDB0((String_1400357E0*)this, tView.pData, tView.nLength);
    }
};

struct Callback_141318A20
{
    unsigned long long nState;              // 0x00
    char aData[0x20];

    Callback_141318A20(Storage_14006E5A0* pSource)
    {
        nState = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, pSource);
    }
};

// A pattern, its callback and its compiled expression.
struct Record_13A7D40
{
    Text_141318A20 tText;                   // 0x00
    Callback_141318A20 tCallback;           // 0x28
    Holder_14130A520 tCode;                 // 0x50

    Record_13A7D40(const View_141318A20& tPattern, Storage_14006E5A0* pCallback)
        : tText(tPattern), tCallback(pCallback), tCode(tText)
    {
    }
};
void sub_0000000141319000(Record_13A7D40** owner);   // 0x0000000141319000

struct RecordPtr_141318A20
{
    Record_13A7D40* p;

    ~RecordPtr_141318A20() { sub_0000000141319000(&p); }
};

struct Map_141319F60;
struct Result_141319F60
{
    void* aData[3];
};
Result_141319F60* Emplace(Map_141319F60* pMap, Result_141319F60* pResult, const int* pKey, RecordPtr_141318A20* pValue);   // 0x0000000141319F60

struct Object_141318A20
{
    char unk0x00[0xD0];
    char aMap[0x20];                        // 0xD0
    int nNextId;                            // 0xF0
};

inline void Insert_141318A20(Map_141319F60* pMap, const int& nId, Record_13A7D40* pRecord)
{
    RecordPtr_141318A20 tRecord = { pRecord };
    Result_141319F60 tResult;
    Emplace(pMap, &tResult, &nId, &tRecord);
}

// Compiles the pattern, keeps it with its callback under a new id and returns the id.
// 0x0000000141318A20
int sub_0000000141318A20(Object_141318A20* pThis, const View_141318A20& tPattern, Storage_14006E5A0* pCallback)
{
    int nId = pThis->nNextId++;
    Map_141319F60* pMap = (Map_141319F60*)pThis->aMap;
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Record_13A7D40), 0x10);
        Insert_141318A20(pMap, nId, pMemory ? new (pMemory) Record_13A7D40(tPattern, pCallback) : nullptr);
    }
    return nId;
}

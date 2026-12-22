#include "D2R/Allocator.h"

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Text_1413A7760;
struct Holder_141399380
{
    void* pCode;                            // 0x00
    void* pExtra;                           // 0x08

    Holder_141399380(const Text_1413A7760& tText);
};
bool sub_0000000141399380(Holder_141399380* pThis, const void* pData, int nSize);   // 0x0000000141399380
void* sub_00000001412E6BF0(const void* pCode, int nOptions, const char** ppError);   // 0x00000001412E6BF0

struct View_1413A7760
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};

inline Holder_141399380::Holder_141399380(const Text_1413A7760& tText)
    : pCode(nullptr), pExtra(nullptr)
{
    sub_0000000141399380(this, *(const char**)&tText, 0);
    const char* pError;
    pExtra = sub_00000001412E6BF0(pCode, 0, &pError);
}

struct Text_1413A7760
{
    const char* pText;                      // 0x00
    char unk0x08[0x20];

    Text_1413A7760(const View_1413A7760& tView)
    {
        sub_000000014005CDA0((String_140035890*)this, tView.pData, tView.nLength);
    }
};

struct Callback_1413A7760
{
    unsigned long long nState;              // 0x00
    char aData[0x20];

    Callback_1413A7760(Storage_1400781C0* pSource)
    {
        nState = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, pSource);
    }
};

// A pattern, its callback and its compiled expression.
struct Record_13A7D40
{
    Text_1413A7760 tText;                   // 0x00
    Callback_1413A7760 tCallback;           // 0x28
    Holder_141399380 tCode;                 // 0x50

    Record_13A7D40(const View_1413A7760& tPattern, Storage_1400781C0* pCallback)
        : tText(tPattern), tCallback(pCallback), tCode(tText)
    {
    }
};
void sub_00000001413A7D40(Record_13A7D40** owner);   // 0x00000001413A7D40

struct RecordPtr_1413A7760
{
    Record_13A7D40* p;

    ~RecordPtr_1413A7760() { sub_00000001413A7D40(&p); }
};

struct Map_1413A8CA0;
struct Result_1413A8CA0
{
    void* aData[3];
};
Result_1413A8CA0* sub_00000001413A8CA0(Map_1413A8CA0* pMap, Result_1413A8CA0* pResult, const int* pKey, RecordPtr_1413A7760* pValue);   // 0x00000001413A8CA0

struct Object_1413A7760
{
    char unk0x00[0xD0];
    char aMap[0x20];                        // 0xD0
    int nNextId;                            // 0xF0
};

inline void Insert_1413A7760(Map_1413A8CA0* pMap, const int& nId, Record_13A7D40* pRecord)
{
    RecordPtr_1413A7760 tRecord = { pRecord };
    Result_1413A8CA0 tResult;
    sub_00000001413A8CA0(pMap, &tResult, &nId, &tRecord);
}

// Compiles the pattern, keeps it with its callback under a new id and returns the id.
// 0x00000001413A7760
int sub_00000001413A7760(Object_1413A7760* pThis, const View_1413A7760& tPattern, Storage_1400781C0* pCallback)
{
    int nId = pThis->nNextId++;
    Map_1413A8CA0* pMap = (Map_1413A8CA0*)pThis->aMap;
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Record_13A7D40), 0x10);
        Insert_1413A7760(pMap, nId, pMemory ? new (pMemory) Record_13A7D40(tPattern, pCallback) : nullptr);
    }
    return nId;
}

// DebugReader.h (D2Common): starts a new record: takes one from the reader's pool (0x1403CB350), clears its data,
// links it at the front of the reader's record list (end node +0x08, count +0x18), fills the data with 0xFF and
// makes it the current record (+0x28) at index count - 1 (+0x30), offset 0 (+0x20).

typedef unsigned long long size_t;

extern "C" void* memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)

struct sub_00000001403CB350_Link
{
    sub_00000001403CB350_Link* pNext;                  // +0x00
    sub_00000001403CB350_Link* pPrev;                  // +0x08
};

struct sub_00000001403CB350_Record : sub_00000001403CB350_Link
{
    char aData[0x1EB];                                 // +0x10
};

struct sub_00000001403CB350_Reader
{
    void* pPool;                                       // +0x00
    sub_00000001403CB350_Link tRecords;                // +0x08 (the list's end node)
    unsigned long long nCount;                         // +0x18
    int nOffset;                                       // +0x20
    char* pCurrent;                                    // +0x28
    int nIndex;                                        // +0x30
};

sub_00000001403CB350_Record* sub_00000001403CB350(sub_00000001403CB350_Reader* pReader);   // 0x00000001403CB350

// 0x00000001403CACE0
void sub_00000001403CACE0(sub_00000001403CB350_Reader* pReader)
{
    sub_00000001403CB350_Record* pRecord = sub_00000001403CB350(pReader);
    memset(pRecord->aData, 0, sizeof(pRecord->aData));

    pRecord->pNext = pReader->tRecords.pNext;
    pRecord->pPrev = &pReader->tRecords;
    pReader->tRecords.pNext = pRecord;
    pRecord->pNext->pPrev = pRecord;
    ++pReader->nCount;

    memset(pRecord->aData, 0xFF, sizeof(pRecord->aData));
    pReader->nIndex = (int)pReader->nCount - 1;
    pReader->pCurrent = pRecord->aData;
    pReader->nOffset = 0;
}

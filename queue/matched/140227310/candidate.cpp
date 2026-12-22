struct Record_140227310
{
    int n00;                                // 0x00
    int nId;                                // 0x04
};
struct Object_140227310
{
    char pad000[0x608];
    Record_140227310* pRecord;              // 0x608
};
Record_140227310* sub_000000014015F340();   // 0x000000014015F340

// Whether the object's record is the current one; true as well when there is no current record.
// 0x0000000140227310
bool sub_0000000140227310(Object_140227310* pObject)
{
    Record_140227310* pCurrent = sub_000000014015F340();
    if (!pCurrent)
        return true;
    Record_140227310* pRecord = pObject->pRecord;
    if (pRecord && pCurrent->nId - pRecord->nId == 0)
        return true;
    return false;
}

// Runs 0x141A4B380 on the member at +0x08 of the record at +0x10, then deletes the record's lock (+0x00).

struct D2LogLockStrc;

struct sub_0000000141B48C20_Record
{
    char tLock[0x8];                                 // +0x00 (D2LogLockStrc)
    char tMember;                                    // +0x08
};

struct sub_0000000141B48C20_Object
{
    char _unk0x00[0x10];
    sub_0000000141B48C20_Record tRecord;             // +0x10
};

void sub_0000000141A4B380(void* pMember);   // 0x0000000141A4B380
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

// 0x0000000141B48C20
void sub_0000000141B48C20(sub_0000000141B48C20_Object* pObject)
{
    sub_0000000141B48C20_Record* pRecord = &pObject->tRecord;
    sub_0000000141A4B380(&pRecord->tMember);
    sub_0000000140078D20_DeleteLock((D2LogLockStrc*)pRecord->tLock);
}

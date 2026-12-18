// Clears the flag at +0x1CD, then runs 0x1411EDDF0 with the object and mode 6 into a 16-byte record.

struct sub_00000001411CE590_Record
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08

    sub_00000001411CE590_Record() {}
};

struct sub_00000001411CE590_Object
{
    char _unk0x000[0x1CD];
    bool bFlag;                                      // +0x1CD
};

void sub_00000001411EDDF0(sub_00000001411CE590_Record* pRecord, sub_00000001411CE590_Object* pObject, int nMode);   // 0x00000001411EDDF0

// 0x00000001411CE590
void sub_00000001411CE590(sub_00000001411CE590_Object* pObject)
{
    pObject->bFlag = false;
    sub_00000001411CE590_Record tRecord;
    sub_00000001411EDDF0(&tRecord, pObject, 6);
}

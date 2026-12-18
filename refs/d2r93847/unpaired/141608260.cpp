// Releases the record's object through 0x1415DCE20 and clears the 32-byte record; returns 0. Written from the
// disassembly.

struct sub_0000000141608260_Record
{
    void* pObject;                                   // +0x00
    void* aData[3];                                  // +0x08
};

void sub_00000001415DCE20(void* pSelf, void* pObject);   // 0x00000001415DCE20

// 0x0000000141608260
int sub_0000000141608260(void* pSelf, sub_0000000141608260_Record* pRecord)
{
    if (pRecord)
    {
        if (pRecord->pObject)
        {
            sub_00000001415DCE20(pSelf, pRecord->pObject);
        }

        *pRecord = sub_0000000141608260_Record();
    }

    return 0;
}

// Closes the parts in order and returns the first error: 0x1415AEA90 on the member at +0x1C0, then 0x1415AC630 on
// the section at +0x328 when there is one. Written from the disassembly.

struct sub_00000001415D2590_Object
{
    char _unk0x000[0x1C0];
    unsigned char aMember1C0[0x168];                 // +0x1C0
    void* hSection;                                  // +0x328
};

int sub_00000001415AEA90(void* pMember);   // 0x00000001415AEA90
int sub_00000001415AC630(void* hSection);   // 0x00000001415AC630

// 0x00000001415D2590
int sub_00000001415D2590(sub_00000001415D2590_Object* pObject)
{
    int nResult = sub_00000001415AEA90(pObject->aMember1C0);
    if (nResult)
    {
        return nResult;
    }
    if (pObject->hSection)
    {
        nResult = sub_00000001415AC630(pObject->hSection);
        if (nResult)
        {
            return nResult;
        }
    }

    return 0;
}

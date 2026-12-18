// Stores 0x1410FB1B0's byte for the entry's +0x02 at its +0x78, then hands the range at +0x08/+0x10 to
// 0x1410FAEB0 on that byte. Written from the disassembly.

struct sub_00000001410F64D0_Entry
{
    char _unk0x00[0x2];
    unsigned char aKey[0x76];                        // +0x02
    unsigned char nValue;                            // +0x78
};

struct sub_00000001410F64D0_Object
{
    void* p00;                                       // +0x00
    void* pBegin;                                    // +0x08
    void* pEnd;                                      // +0x10
};

unsigned char sub_00000001410FB1B0(void* pKey);   // 0x00000001410FB1B0
void sub_00000001410FAEB0(unsigned char* pValue, void* pBegin, void* pEnd);   // 0x00000001410FAEB0

// 0x00000001410F64D0
void sub_00000001410F64D0(sub_00000001410F64D0_Object* pObject, sub_00000001410F64D0_Entry* pEntry)
{
    unsigned char* pValue = &pEntry->nValue;
    *pValue = sub_00000001410FB1B0(pEntry->aKey);
    sub_00000001410FAEB0(pValue, pObject->pBegin, pObject->pEnd);
}

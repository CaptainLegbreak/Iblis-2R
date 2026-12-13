extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_0000000140752410(void* pObject);   // 0x0000000140752410
void sub_0000000140A7D770(void* pField);   // 0x0000000140A7D770

struct Field_1411BCB30
{
    char aData[0x10];
};
struct FieldArray_1411BCB30
{
    Field_1411BCB30* pData;   // 0x00
    unsigned long long nCount;   // 0x08
};
struct FieldSet_1411BCB30
{
    FieldArray_1411BCB30* pFields;   // 0x00

    void ClearFallback()
    {
        for (int i = 0; i < pFields->nCount; i++)
        {
            sub_0000000140A7D770(&pFields->pData[i]);
        }
        pFields->nCount = 0;
    }
    void Clear()
    {
        if (pFields)
        {
            ClearFallback();
        }
    }
};
struct Object_1411BCB30
{
    void* pVtbl;   // 0x00
    FieldSet_1411BCB30 tFields;   // 0x08
    unsigned int aHasBits[1];   // 0x10
    char pad14[0x18 - 0x14];
    void* pOwned;   // 0x18
};

// Releases the owned object when flag 1 is set, clears the flags, then deletes every field and empties the field array.
// 0x00000001411BCB30
void sub_00000001411BCB30(Object_1411BCB30* pThis)
{
    if ((pThis->aHasBits[0] & 1) && pThis->pOwned)
    {
        sub_0000000140752410(pThis->pOwned);
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tFields.Clear();
}

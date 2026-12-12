// For a record of type 3, returns the int at +0x30 of the object it points to at +0x10, or 0.
struct Rec1402D78D0
{
    int nType;
    int nUnk4;
    long long nUnk8;
    char* pData;
};

// 0x00000001402D78D0
int sub_00000001402D78D0(const Rec1402D78D0* pRec)
{
    if (pRec && pRec->nType == 3 && pRec->pData)
    {
        int* pValue = (int*)(pRec->pData + 0x30);
        if (pValue)
            return *pValue;
    }
    return 0;
}

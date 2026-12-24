// iblis: std:c++17
struct Record_1400DD5D0;
struct StatList;
struct StatRecord;
struct Unit;
int sub_0000000140283810(Unit *, int, int);   // 0x0000000140283810
StatList* sub_0000000140283DB0(Unit *, Unit *, int, int);   // 0x0000000140283DB0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int BaseStat(StatList *, int, StatRecord *);   // 0x000000014020BB00
void STATLIST_AddStat(unsigned char, StatList *, int, int, unsigned short);   // 0x000000014020E2F0

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x0000000140286120
long long sub_0000000140286120(unsigned char nArg1, long long nArg2, void* pArg3, void* pArg4, long long pArg5, long long nArg6, int nArg7, int nArg8, int nArg9)
{
    int nValue1;
    void* pValue1;
    void* pValue2;

    nValue1 = sub_0000000140283810((Unit *)pArg4, *(int *)(pArg5 + 8), *(int *)(pArg5 + 0xc));
    if (nValue1 != 0)
    {
        pValue1 = sub_0000000140283DB0((Unit *)pArg3, (Unit *)pArg4, nArg8, nArg9);
        if (pValue1 != nullptr)
        {
            if (nArg7 != 0)
            {
                pValue2 = sub_00000001400DD5D0(nArg1, 0x7e);
                if (pValue2 == nullptr)
                {
                    nValue1 = 0;
                }
                else
                {
                    nValue1 = BaseStat((StatList *)pValue1, 0x7e0001, (StatRecord *)pValue2);
                }
                nValue1 = -nValue1;
            }
            STATLIST_AddStat(nArg1, (StatList *)pValue1, 0x7e, nValue1, 1);
            return 1;
        }
    }
    return 0;
}

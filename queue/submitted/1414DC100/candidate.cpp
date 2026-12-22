// Initialises a null-terminated list of tables with 0x1414D1860 (libtommath's mp_init_multi); if one fails,
// clears those already set up and returns -2.
#include <stdarg.h>

struct Table_1414D1860
{
    int nCount;         // 0x00
    int nCapacity;      // 0x04
    int n08;            // 0x08
    char pad0C[0x4];
    int* pEntries;      // 0x10
};
int sub_00000001414D1860(Table_1414D1860* pTable);   // 0x00000001414D1860
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs this is free: the block to release is passed in rcx

// 0x00000001414DC100
int sub_00000001414DC100(Table_1414D1860* pTable, ...)
{
    int nResult = 0;
    int n = 0;
    Table_1414D1860* pCur = pTable;
    va_list args;
    va_start(args, pTable);
    while (pCur != nullptr)
    {
        if (sub_00000001414D1860(pCur) != 0)
        {
            va_list cleanArgs;
            pCur = pTable;
            va_start(cleanArgs, pTable);
            while (n-- != 0)
            {
                if (pCur->pEntries != nullptr)
                {
                    for (int i = 0; i < pCur->nCount; i++)
                        pCur->pEntries[i] = 0;
                    sub_000000014157AA04(pCur->pEntries);
                    pCur->pEntries = nullptr;
                    pCur->nCapacity = pCur->nCount = 0;
                    pCur->n08 = 0;
                }
                pCur = va_arg(cleanArgs, Table_1414D1860*);
            }
            va_end(cleanArgs);
            nResult = -2;
            break;
        }
        n++;
        pCur = va_arg(args, Table_1414D1860*);
    }
    va_end(args);
    return nResult;
}

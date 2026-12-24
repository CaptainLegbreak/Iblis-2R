// Initialises a null-terminated list of tables with 0x141443230 (libtommath's mp_init_multi); if one fails,
// clears those already set up and returns -2.
#include <stdarg.h>

struct Table_141443230
{
    int nCount;         // 0x00
    int nCapacity;      // 0x04
    int n08;            // 0x08
    char pad0C[0x4];
    int* pEntries;      // 0x10
};
int sub_0000000141443230(Table_141443230* pTable);   // 0x0000000141443230
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs this is free: the block to release is passed in rcx

// 0x000000014144DAD0
int sub_000000014144DAD0(Table_141443230* pTable, ...)
{
    int nResult = 0;
    int n = 0;
    Table_141443230* pCur = pTable;
    va_list args;
    va_start(args, pTable);
    while (pCur != nullptr)
    {
        if (sub_0000000141443230(pCur) != 0)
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
                    sub_00000001414E8158(pCur->pEntries);
                    pCur->pEntries = nullptr;
                    pCur->nCapacity = pCur->nCount = 0;
                    pCur->n08 = 0;
                }
                pCur = va_arg(cleanArgs, Table_141443230*);
            }
            va_end(cleanArgs);
            nResult = -2;
            break;
        }
        n++;
        pCur = va_arg(args, Table_141443230*);
    }
    va_end(args);
    return nResult;
}

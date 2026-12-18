// Looks the id up in the table at 0x14235CAB0 (0x1401F54D0 fills a 32-byte result) and returns what it returns.

struct sub_00000001401F5C70_Result
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
    void* pThird;                                    // +0x10
    void* pFourth;                                   // +0x18

    sub_00000001401F5C70_Result() {}
};

void* sub_00000001401F54D0(void* pTable, sub_00000001401F5C70_Result* pResult, int* pId);   // 0x00000001401F54D0
extern char g_000000014235CAB0;   // 0x000000014235CAB0

// 0x00000001401F5C70
void* sub_00000001401F5C70(int nId)
{
    sub_00000001401F5C70_Result tResult;
    return sub_00000001401F54D0(&g_000000014235CAB0, &tResult, &nId);
}

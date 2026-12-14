struct Callable_1401AE050;
typedef void (*Manager_1401AE050)(int nOp, Callable_1401AE050* pSource, Callable_1401AE050* pDest);

// A type-erased callable: its manager moves (op 1) or destroys (op 2) the stored data.
struct Callable_1401AE050
{
    Manager_1401AE050 pfnManager;       // 0x00
    void* pData;                        // 0x08
    void* pExtra;                       // 0x10
};

void sub_0000000140087430(int nOp, Callable_1401AE050* pSource, Callable_1401AE050* pDest);   // 0x0000000140087430
// iblis: differs a folded do-nothing function; here it is the empty callable's manager

// Swaps two callables through a temporary, using each manager to move the stored data.
// 0x00000001401AE050
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond)
{
    Callable_1401AE050 tTemp;
    tTemp.pData = 0;
    tTemp.pfnManager = sub_0000000140087430;
    pFirst->pfnManager(1, pFirst, &tTemp);
    pSecond->pfnManager(1, pSecond, pFirst);
    pFirst->pfnManager(1, &tTemp, pSecond);
    Manager_1401AE050 pfnFirst = pFirst->pfnManager;
    pFirst->pfnManager = pSecond->pfnManager;
    pSecond->pfnManager = pfnFirst;
    tTemp.pfnManager(2, &tTemp, 0);
}

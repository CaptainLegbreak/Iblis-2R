struct Callable_140170700;
typedef void (*Manager_140170700)(int nOp, Callable_140170700* pSource, Callable_140170700* pDest);

// A type-erased callable: its manager moves (op 1) or destroys (op 2) the stored data.
struct Callable_140170700
{
    Manager_140170700 pfnManager;       // 0x00
    void* pData;                        // 0x08
    void* pExtra;                       // 0x10
};

void sub_0000000140078600(int nOp, Callable_140170700* pSource, Callable_140170700* pDest);   // 0x0000000140078600
// iblis: differs a folded do-nothing function; here it is the empty callable's manager

// Swaps two callables through a temporary, using each manager to move the stored data.
// 0x0000000140170700
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond)
{
    Callable_140170700 tTemp;
    tTemp.pData = 0;
    tTemp.pfnManager = sub_0000000140078600;
    pFirst->pfnManager(1, pFirst, &tTemp);
    pSecond->pfnManager(1, pSecond, pFirst);
    pFirst->pfnManager(1, &tTemp, pSecond);
    Manager_140170700 pfnFirst = pFirst->pfnManager;
    pFirst->pfnManager = pSecond->pfnManager;
    pSecond->pfnManager = pfnFirst;
    tTemp.pfnManager(2, &tTemp, 0);
}

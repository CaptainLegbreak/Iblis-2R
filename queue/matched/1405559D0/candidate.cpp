// A type-erased value (EnTT basic_any shape): its first member is the operation function, called as
// pfnVtable(nOperation, pAny, pOther). Operation 8 fills a type info, 4 returns the stored object's address.
// If the stored type's id equals this instantiation's type id, the object is passed on to sub_0000000140177610,
// otherwise null is.
struct StringView
{
    const char* szData;
    unsigned long long nLength;
};

struct TypeInfo
{
    unsigned int nIndex;
    unsigned int nId;
    StringView tName;

    TypeInfo() : nIndex(0), nId(0), tName()
    {
    }
};

struct Any
{
    void* (*pfnVtable)(int nOperation, const Any* pAny, void* pOther);
};

int sub_000000014056AE60();   // 0x000000014056AE60
struct D2EventDispatcher;
void sub_0000000140177610(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177610

// 0x00000001405559D0
void sub_00000001405559D0(Any* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    TypeInfo tInfo;
    pAny->pfnVtable(8, pAny, &tInfo);
    sub_000000014056AE60();
    void* pObject = nullptr;
    if (tInfo.nId == sub_000000014056AE60())
    {
        // the operation function read into a local first: the original loads it into rax before setting up the call
        void* (*pfnVtable)(int, const Any*, void*) = pAny->pfnVtable;
        pObject = pfnVtable(4, pAny, nullptr);
    }
    sub_0000000140177610((D2EventDispatcher*)pObject, pArg1, (const int*)pArg2, (const int*)pArg3);
}

class ITarget_1409899B0
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void Apply(void* pValue, void* pArg2, void* pArg3, int bHasValue, void** ppValue);
};

struct Entry_1409899B0
{
    int nType;          // 0x00
    char pad_0004[0x4]; // 0x04
    void* pValue;       // 0x08
};

struct List_1409899B0
{
    char pad_0000[0x20];       // 0x00
    Entry_1409899B0* pEntries; // 0x20
    unsigned long long nCount; // 0x28
};

struct Source_1409899B0
{
    char pad_0000[0x10]; // 0x00
    void* pValue;        // 0x10
};

struct Node_1409899B0
{
    char pad_0000[0x20];       // 0x00
    List_1409899B0* pList;     // 0x20
    char pad_0028[0x8];        // 0x28
    Source_1409899B0* pSource; // 0x30
};

struct Context_1409899B0
{
    char pad_0000[0x10];        // 0x00
    ITarget_1409899B0* pTarget; // 0x10
};

// 0x00000001409899B0
void sub_00000001409899B0(Node_1409899B0* pNode, const Context_1409899B0* pContext)
{
    struct W_pSource_0
    {
        Source_1409899B0* v;
    };
    W_pSource_0 w_pSource;
    w_pSource.v = pNode->pSource;
    Source_1409899B0*& pSource = w_pSource.v;
    List_1409899B0* pList = pNode->pList;
    ITarget_1409899B0* const pTarget = pContext->pTarget;
    void* pValue = pSource->pValue;
    if (pList->nCount > 0 && pList->pEntries[0].nType == 10)
    {
        pTarget->Apply(pList->pEntries->pValue, nullptr, nullptr, pValue != nullptr, &pValue);
    }
}

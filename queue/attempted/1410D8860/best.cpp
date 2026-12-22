// Builds the target reference (the node's own reference narrowed by the name's path, or the given reference) and
// forwards the call with it.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Name_1410D8860
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    int nUnk0C;                             // 0x0C
    int nLengthAndFlags;                    // 0x10
    char unk0x14[0x0C];                     // 0x14
    char aText[8];                          // 0x20
    const char* Text() const { return nLengthAndFlags < 0 ? *(const char* const*)aText : aText; }
    unsigned int Length() const { return nLengthAndFlags & 0x3FFFFFFF; }
};

struct Node_1410D8860
{
    char unk0x00[0x18];
    Shared_0000000140614050* pRef;          // 0x18
};

struct Ref_1410D8860
{
    Shared_0000000140614050* p;
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};

struct Source_1410D8860
{
    Node_1410D8860* pNode;                  // 0x00
    void* pOther;                           // 0x08
};

struct Result_1410D8860;
struct Target_1410D8860
{
    void sub_00000001410D8970(Result_1410D8860* pOut, void* pArg, Ref_1410D8860* pRef, void* pArg5, void* pArg6);   // 0x00000001410D8970
    Result_1410D8860* Call(Result_1410D8860* pOut, void* pArg, const Source_1410D8860* pSource, void* pArg5, void* pArg6);
};

// 0x00000001410D8860
Result_1410D8860* Target_1410D8860::Call(Result_1410D8860* pOut, void* pArg, const Source_1410D8860* pSource, void* pArg5, void* pArg6)
{
    Ref_1410D8860 tRef;
    if (pSource->pNode)
    {
        tRef.p = pSource->pNode->pRef;
        if (tRef.p)
            _InterlockedIncrement(&tRef.p->nRefs);
        Name_1410D8860* pName = (Name_1410D8860*)pSource->pOther;
        if (pName)
        {
            const char* szText = pName->Text();
            if (szText && *szText)
                tRef.sub_00000001407E5090(pName->Text(), pName->Length());
        }
    }
    else
    {
        tRef.p = (Shared_0000000140614050*)pSource->pOther;
        if (tRef.p)
            _InterlockedIncrement(&tRef.p->nRefs);
    }
    sub_00000001410D8970(pOut, pArg, &tRef, pArg5, pArg6);
    Shared_0000000140614050* pShared = tRef.p;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    return pOut;
}

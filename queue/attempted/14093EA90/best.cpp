#include <atomic>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140953530)(void* pMemory, int nFlags);
extern Free_0000000140953530 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

struct Flags_0000000140933290
{
    unsigned char nValue;                   // 0x00
    unsigned char bFirst : 1;               // 0x01
    unsigned char bSecond : 1;
};

class RefObject_0000000140953530
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;                // 0x08
    char unk0x0C[0x04];
    struct Info_14093EA90* pInfo;           // 0x10 (read below as +0x18 through the object's layout)
};

struct Info_14093EA90
{
    char unk0x00[0x10];
    Flags_0000000140933290 tFlags;          // 0x10
};

struct Object_14093EA90
{
    void* pVtbl;                            // 0x00
    long volatile nRefCount;                // 0x08
    char unk0x0C[0x0C];
    Info_14093EA90* pInfo;                  // 0x18
};

struct RefPtr_0000000140953530
{
    RefObject_0000000140953530* p;
    __forceinline RefPtr_0000000140953530(RefObject_0000000140953530* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    __forceinline ~RefPtr_0000000140953530()
    {
        if (p && (*(std::atomic<int>*)&p->nRefCount)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Reader_14093EA90
{
    virtual void Vf0();
    virtual void GetFormat(int* pFormat);   // slot 1
    virtual void* GetData();                // slot 2
    virtual void Vf3();
    virtual int GetCount();                 // slot 4
};

struct Context_14093EA90;
struct Table_140EF1330;
bool sub_0000000140EF1330(Table_140EF1330* pTable, const RefPtr_0000000140953530& tObject, Context_14093EA90* pContext, void* pData);   // 0x0000000140EF1330
bool sub_0000000140F0D630(Reader_14093EA90* pReader, int nValue);   // 0x0000000140F0D630
extern int g_0000000141EBB498;   // 0x0000000141EBB498

struct State_0000000140933290;
void sub_0000000140933290(State_0000000140933290* pState);   // 0x0000000140933290

struct State_14093EA90
{
    int nFirst;                             // 0x00
    int nCount;                             // 0x04
    Reader_14093EA90* pReader;              // 0x08
    char tTable[0x04];                      // 0x10
    int nValue;                             // 0x14
    char unk0x18[0x1C];
    Flags_0000000140933290 tFlags;          // 0x34
};

struct Format_14093EA90
{
    int nFormat;
    int nUnused;
};

// Binds a reader to the state and loads its table; resets the state when that fails. Then copies the object's flags
// and checks the reader's format.
// 0x000000014093EA90
bool sub_000000014093EA90(Format_14093EA90 tFormat, State_14093EA90* pState, Reader_14093EA90* pReader, Context_14093EA90* pContext, Object_14093EA90* pObject)
{
    tFormat.nFormat = 0;
    if (pState->pReader)
    {
        pState->nFirst = 0;
        pState->nCount = 0;
    }
    pState->pReader = pReader;
    bool bFailed = !(pReader && (pState->nFirst = pState->nCount = pReader->GetCount()) != 0
        && sub_0000000140EF1330((Table_140EF1330*)pState->tTable, RefPtr_0000000140953530((RefObject_0000000140953530*)pObject), pContext, pState->pReader->GetData()));
    if (bFailed)
    {
        sub_0000000140933290((State_0000000140933290*)pState);
        return false;
    }
    Info_14093EA90* pInfo = pObject->pInfo;
    if (!pInfo)
        return false;
    pState->tFlags = pInfo->tFlags;
    pState->pReader->GetFormat(&tFormat.nFormat);
    if (g_0000000141EBB498 == tFormat.nFormat && pState->pReader && !sub_0000000140F0D630(pState->pReader, pState->nValue))
        return false;
    return true;
}

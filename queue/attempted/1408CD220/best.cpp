#include <atomic>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140E80E20)(void* pMemory, int nFlags);
extern Free_0000000140E80E20 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

struct Flags_00000001408C1A20
{
    unsigned char nValue;                   // 0x00
    unsigned char bFirst : 1;               // 0x01
    unsigned char bSecond : 1;
};

class RefObject_0000000140E80E20
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;                // 0x08
    char unk0x0C[0x04];
    struct Info_1408CD220* pInfo;           // 0x10 (read below as +0x18 through the object's layout)
};

struct Info_1408CD220
{
    char unk0x00[0x10];
    Flags_00000001408C1A20 tFlags;          // 0x10
};

struct Object_1408CD220
{
    void* pVtbl;                            // 0x00
    long volatile nRefCount;                // 0x08
    char unk0x0C[0x0C];
    Info_1408CD220* pInfo;                  // 0x18
};

struct RefPtr_0000000140E80E20
{
    RefObject_0000000140E80E20* p;
    __forceinline RefPtr_0000000140E80E20(RefObject_0000000140E80E20* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    __forceinline ~RefPtr_0000000140E80E20()
    {
        if (p && (*(std::atomic<int>*)&p->nRefCount)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Reader_1408CD220
{
    virtual void Vf0();
    virtual void GetFormat(int* pFormat);   // slot 1
    virtual void* GetData();                // slot 2
    virtual void Vf3();
    virtual int GetCount();                 // slot 4
};

struct Context_1408CD220;
struct Table_140E6D000;
bool sub_0000000140E6D000(Table_140E6D000* pTable, const RefPtr_0000000140E80E20& tObject, Context_1408CD220* pContext, void* pData);   // 0x0000000140E6D000
bool sub_0000000140E89300(Reader_1408CD220* pReader, int nValue);   // 0x0000000140E89300
extern int g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct State_00000001408C1A20;
void sub_00000001408C1A20(State_00000001408C1A20* pState);   // 0x00000001408C1A20

struct State_1408CD220
{
    int nFirst;                             // 0x00
    int nCount;                             // 0x04
    Reader_1408CD220* pReader;              // 0x08
    char tTable[0x04];                      // 0x10
    int nValue;                             // 0x14
    char unk0x18[0x1C];
    Flags_00000001408C1A20 tFlags;          // 0x34
};

struct Format_1408CD220
{
    int nFormat;
    int nUnused;
};

// Binds a reader to the state and loads its table; resets the state when that fails. Then copies the object's flags
// and checks the reader's format.
// 0x00000001408CD220
bool sub_00000001408CD220(Format_1408CD220 tFormat, State_1408CD220* pState, Reader_1408CD220* pReader, Context_1408CD220* pContext, Object_1408CD220* pObject)
{
    tFormat.nFormat = 0;
    if (pState->pReader)
    {
        pState->nFirst = 0;
        pState->nCount = 0;
    }
    pState->pReader = pReader;
    bool bFailed = !(pReader && (pState->nFirst = pState->nCount = pReader->GetCount()) != 0
        && sub_0000000140E6D000((Table_140E6D000*)pState->tTable, RefPtr_0000000140E80E20((RefObject_0000000140E80E20*)pObject), pContext, pState->pReader->GetData()));
    if (bFailed)
    {
        sub_00000001408C1A20((State_00000001408C1A20*)pState);
        return false;
    }
    Info_1408CD220* pInfo = pObject->pInfo;
    if (!pInfo)
        return false;
    pState->tFlags = pInfo->tFlags;
    pState->pReader->GetFormat(&tFormat.nFormat);
    if (g_0000000141DCC0C4 == tFormat.nFormat && pState->pReader && !sub_0000000140E89300(pState->pReader, pState->nValue))
        return false;
    return true;
}

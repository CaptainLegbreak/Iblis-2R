struct Owner_1409EBFA0;
struct State_1409EBFA0;

typedef void (*Callback_1409EBFA0)();

struct Functions_1409EBFA0
{
    void* pfnFirst;
    void (*pfnPost)(void* pTarget, Owner_1409EBFA0* pOwner, int nId, Callback_1409EBFA0 pfnCallback, void* pReserved, State_1409EBFA0* pState);
};

struct State_1409EBFA0
{
    char aPadding[0x10];
    int nId;
    char aPadding2[0x84];
    void* pTarget;
    char aPadding3[0x238];
    Functions_1409EBFA0* pFunctions;

    void Post(Owner_1409EBFA0* pOwner, Callback_1409EBFA0 pfnCallback)
    {
        pFunctions->pfnPost(pTarget, pOwner, nId, pfnCallback, nullptr, this);
    }
};

struct Owner_1409EBFA0
{
    State_1409EBFA0* pState;
};

void sub_00000001409EBF80();   // 0x00000001409EBF80

// 0x00000001409EBFA0
void sub_00000001409EBFA0(Owner_1409EBFA0* pOwner)
{
    pOwner->pState->Post(pOwner, sub_00000001409EBF80);
}

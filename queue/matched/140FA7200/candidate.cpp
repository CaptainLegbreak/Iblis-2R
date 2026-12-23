struct StateObject
{
    char aPadding[0x1B8];
    int nState;
};

struct Panel_140FA6AF0;
bool sub_0000000140FA6AF0(Panel_140FA6AF0* pPanel, bool bAgain);   // 0x0000000140FA6AF0
void* sub_0000000140FA7240(StateObject* pObject, void* pResult);   // 0x0000000140FA7240

// 0x0000000140FA7200
void* sub_0000000140FA7200(StateObject* pObject, void* pResult)
{
    if (pObject->nState == 6)
    {
        sub_0000000140FA6AF0((Panel_140FA6AF0*)pObject, 0);
    }
    sub_0000000140FA7240(pObject, pResult);
    return pResult;
}

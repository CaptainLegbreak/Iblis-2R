struct StateObject
{
    char aPadding[0x1B8];
    int nState;
};

struct Panel_140F227C0;
bool sub_0000000140F227C0(Panel_140F227C0* pPanel, bool bAgain);   // 0x0000000140F227C0
void* sub_0000000140F22F10(StateObject* pObject, void* pResult);   // 0x0000000140F22F10

// 0x0000000140F22ED0
void* sub_0000000140F22ED0(StateObject* pObject, void* pResult)
{
    if (pObject->nState == 6)
    {
        sub_0000000140F227C0((Panel_140F227C0*)pObject, 0);
    }
    sub_0000000140F22F10(pObject, pResult);
    return pResult;
}

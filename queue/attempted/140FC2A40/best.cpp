struct Source_140FC2A40
{
    void* pData;
    int nA;
    int nB;
};

struct Params_140FC2A40
{
    void* pData;
    int nA;
    int nB;
    int nKind;
};

void* sub_0000000140FBF8D0(void* pTarget, void* pArg6, int nArg4, int nArg5, Params_140FC2A40* pParams, void* pArg3);   // 0x0000000140FBF8D0

// 0x0000000140FC2A40
void* sub_0000000140FC2A40(const Source_140FC2A40* pSource, void* pTarget, void* pArg3, int nArg4, int nArg5, void* pArg6)
{
    Params_140FC2A40 tParams;
    tParams.pData = pSource->pData;
    tParams.nA = pSource->nA;
    tParams.nB = pSource->nB;
    tParams.nKind = 0x22;
    return sub_0000000140FBF8D0(pTarget, pArg6, nArg4, nArg5, &tParams, pArg3);
}

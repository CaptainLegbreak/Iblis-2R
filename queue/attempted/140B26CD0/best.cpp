int sub_0000000140B26BC0(void* pContext, int* pValue, void* pArg3, void* pArg4, int nFlags);   // 0x0000000140B26BC0

// Maps the mode (1 or 2) to the callee's flags, runs it on a copy of the value, and on success writes the value
// back and clears the out-word. Returns 1 on success, 0 when the callee fails.
// 0x0000000140B26CD0
int sub_0000000140B26CD0(void* pContext, int* pValue, void* pArg3, void* pArg4, int* pResult, int nMode)
{
    int nFlags;
    if (nMode == 1)
        nFlags = 9;
    else if (nMode == 2)
        nFlags = 1;
    else
        nFlags = -1;
    int nCopy = *pValue;
    if (sub_0000000140B26BC0(pContext, &nCopy, pArg3, pArg4, nFlags))
        return 0;
    *pValue = nCopy;
    *pResult = 0;
    return 1;
}

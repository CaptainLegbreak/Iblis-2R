// Gives up one reference counted at +0x30 and passes the handle on to 0x141A66110 (0x80000000, no extra arguments);
// a negative handle returns 0 without doing so. Written from the disassembly.

struct sub_0000000141A66620_Object
{
    char _unk0x00[0x30];
    int nCount;                                      // +0x30
};

int sub_0000000141A66110(sub_0000000141A66620_Object* pObject, const int* pHandle, unsigned int nFlags, int nArg4, void* pArg5, bool bArg6);   // 0x0000000141A66110

// 0x0000000141A66620
int sub_0000000141A66620(sub_0000000141A66620_Object* pObject, const int* pHandle)
{
    if (*pHandle >= 0)
    {
        --pObject->nCount;
        return sub_0000000141A66110(pObject, pHandle, 0x80000000, 0, nullptr, false);
    }

    return 0;
}

// Runs 0x141047A00 on the object; when it succeeds (0), hands the buffer at +0x38 to the caller and clears it
// (+0x38, +0x40). Returns 0x141047A00's result. Written from the disassembly.

struct sub_0000000141047B70_Object
{
    char _unk0x00[0x38];
    void* pData;                                     // +0x38
    unsigned long long nSize;                        // +0x40
};

int sub_0000000141047A00(sub_0000000141047B70_Object* pObject, void* pArg);   // 0x0000000141047A00

// 0x0000000141047B70
int sub_0000000141047B70(sub_0000000141047B70_Object* pObject, void* pArg, void** ppData)
{
    const int nResult = sub_0000000141047A00(pObject, pArg);
    if (nResult == 0)
    {
        *ppData = pObject->pData;
        pObject->pData = nullptr;
        pObject->nSize = 0;
    }

    return nResult;
}

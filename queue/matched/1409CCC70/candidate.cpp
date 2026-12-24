struct Handle
{
    void* p;                                // 0x00
};

typedef void (*InitCallback)(void* pObject, void* pValue, void* pArg);

struct Factory_1409CCC70
{
    Handle Create(void* pKey, void** ppObject);   // 0x00000001409CBEC0
    Handle CreateAndInit(void* pKey, InitCallback pfInit, void* pArg);
};

// 0x00000001409CCC70
Handle Factory_1409CCC70::CreateAndInit(void* pKey, InitCallback pfInit, void* pArg)
{
    void* pObject = nullptr;
    Handle hResult = Create(pKey, &pObject);
    pfInit(pObject, hResult.p, pArg);
    return hResult;
}

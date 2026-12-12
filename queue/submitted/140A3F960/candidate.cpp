struct Handle
{
    void* pValue;                           // 0x00
};

typedef void (*InitCallback)(void* pObject, void* pValue, void* pArg);

struct Factory_140A3F960
{
    Handle Create(void* pKey, void** ppObject);   // 0x0000000140A3EBB0
    Handle CreateAndInit(void* pKey, InitCallback pfInit, void* pArg);
};

// 0x0000000140A3F960
Handle Factory_140A3F960::CreateAndInit(void* pKey, InitCallback pfInit, void* pArg)
{
    void* pObject = nullptr;
    Handle hResult = Create(pKey, &pObject);
    pfInit(pObject, hResult.pValue, pArg);
    return hResult;
}

struct Storage_1407015B0;
void* sub_00000001407015B0(int nOp, Storage_1407015B0* pSrc, void* pDst);   // 0x00000001407015B0
struct Storage_1407016C0;
void* sub_00000001407016C0(int nOp, Storage_1407016C0* pSrc, void* pDst);   // 0x00000001407016C0

int sub_0000000140599CD0();   // 0x0000000140599CD0


struct Name_1406FE660
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FE660() : pData(nullptr), nSize(0) {}
};
struct Info_1406FE660
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FE660 tName;                        // 0x08

    Info_1406FE660(int nSignature, int nType, Name_1406FE660 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Object_1406FE660 { int nUnknown; int nId; };
struct Value_1406FE660
{
    Object_1406FE660* pObject;
    bool operator==(const Value_1406FE660& o) const
    {
        if (!pObject)
            return !o.pObject;
        if (!o.pObject)
            return false;
        return pObject->nId == o.pObject->nId;
    }
};
struct Storage_1406FE660
{
    void* pfManager;                        // 0x00
    Value_1406FE660 tValue;                      // 0x08
};
struct RefStorage_1406FE660
{
    void* pfManager;                        // 0x00
    Value_1406FE660* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x00000001406FE660
void* sub_00000001406FE660(int nOp, Storage_1406FE660* pSrc, void* pDst)
{
    Value_1406FE660* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FE660*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<Value_1406FE660*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_1406FE660*>(pDst)->pValue = pValue;
        static_cast<RefStorage_1406FE660*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407015B0 : (void*)&sub_00000001407016C0;
        return nullptr;
    case 8:
    {

        *static_cast<Info_1406FE660*>(pDst) = Info_1406FE660(sub_0000000140599CD0(), sub_0000000140599CD0(), Name_1406FE660());
        return nullptr;
    }
    }
    return nullptr;
}

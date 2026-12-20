extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Allocator_1409D8670
{
    void* pUser;
    void* (*pfnAlloc)(Allocator_1409D8670* pAllocator, unsigned int nSize);
    void (*pfnFree)(Allocator_1409D8670* pAllocator, void* pMemory);
    void* (*pfnRealloc)(Allocator_1409D8670* pAllocator, unsigned int nOldSize, unsigned int nNewSize, void* pMemory);
};

struct Owner_1409D8670
{
    char unk00[0x38];
    int nObjectCount;
    void** ppObjects;
    char unk48[0x50];
    Allocator_1409D8670* pAllocator;
};

struct Header_1409D8670
{
    Owner_1409D8670* pOwner;
    void* pUser;
};

struct Object_1409D8670;

struct ObjectType_1409D8670
{
    int nSize;
    int (*pfnInit)(Object_1409D8670* pObject, void* pArg);
    void (*pfnDestroy)(Object_1409D8670* pObject);
};

struct Object_1409D8670
{
    Header_1409D8670 tHeader;
    ObjectType_1409D8670* pType;
};

static inline void DestroyObject_1409D8670(Object_1409D8670* pObject)
{
    Allocator_1409D8670* pAllocator = pObject->tHeader.pOwner->pAllocator;
    if (pObject->pType->pfnDestroy)
        pObject->pType->pfnDestroy(pObject);
    pAllocator->pfnFree(pAllocator, pObject);
}

// 0x00000001409D8670
int sub_00000001409D8670(ObjectType_1409D8670* pType, void* pArg, Header_1409D8670* pHeader, Object_1409D8670** ppObject)
{
    if (!pType || !pHeader)
        return 6;
    Owner_1409D8670* pOwner = pHeader->pOwner;
    if (!pOwner)
        return 6;

    int nSize = pType->nSize;
    Allocator_1409D8670* pAllocator = pOwner->pAllocator;
    Object_1409D8670* pObject = nullptr;
    Object_1409D8670* pResult;
    int nError;

    if (nSize > 0)
    {
        pObject = (Object_1409D8670*)pAllocator->pfnAlloc(pAllocator, nSize);
        if (!pObject)
        {
            nError = 0x40;
            pResult = pObject;
            goto done;
        }
    }
    else if (nSize < 0)
    {
        nError = 6;
        pResult = nullptr;
        goto done;
    }

    pResult = pObject;
    if (nSize > 0)
        memset(pObject, 0, nSize);
    pObject->tHeader = *pHeader;
    pObject->pType = pType;

    if (pType->pfnInit)
    {
        nError = pType->pfnInit(pObject, pArg);
        if (nError)
            goto destroy;
    }

    {
        int nOldCount = pOwner->nObjectCount;
        void** ppOldObjects = pOwner->ppObjects;
        int nNewCount = nOldCount + 1;
        if (nOldCount < 0)
        {
            nError = 6;
            goto restore;
        }
        if (nNewCount > 0x0FFFFFFF)
        {
            nError = 10;
            goto restore;
        }
        int nOldBytes = nOldCount * 8;
        int nNewBytes = nNewCount * 8;
        void** ppObjects;
        if (nOldCount == 0)
        {
            ppObjects = (void**)pAllocator->pfnAlloc(pAllocator, nNewBytes);
            if (!ppObjects)
            {
                pOwner->ppObjects = nullptr;
                nError = 0x40;
                goto destroy;
            }
        }
        else
        {
            ppObjects = (void**)pAllocator->pfnRealloc(pAllocator, nOldBytes, nNewBytes, ppOldObjects);
            if (!ppObjects)
            {
                nError = 0x40;
                goto restore;
            }
        }
        if (nNewBytes > nOldBytes)
            memset((char*)ppObjects + nOldBytes, 0, nNewBytes - nOldBytes);
        pOwner->ppObjects = ppObjects;
        ppObjects[pOwner->nObjectCount] = pObject;
        ++pOwner->nObjectCount;
        nError = 0;
        pResult = pObject;
        goto done;

    restore:
        pOwner->ppObjects = ppOldObjects;
    }

destroy:
    DestroyObject_1409D8670(pObject);
    pResult = nullptr;

done:
    if (ppObject)
        *ppObject = pResult;
    return nError;
}

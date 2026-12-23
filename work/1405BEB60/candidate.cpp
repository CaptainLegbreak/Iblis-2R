// Plan:
// 1. Reject a non-tag-3 descriptor; parse its bytes into the stack JSON object with 1407C8A30.
// 2. Hand the parsed object to 1406E4C00 and require the tagged callback object to be present.
// 3. Build the "dependencies" key and scan 0x20-byte JSON members for a matching name with tag 3.
// 4. Invoke callback slot 1 on handle->object+0x70 and the member value, destroy locals, set +0x128 and return.

#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Handle_1405EBE50
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline ~Handle_1405EBE50()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

void sub_000000014006A120(void* pObject);   // 0x000000014006A120

struct JsonValue_1405BEB60
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08

    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    const JsonValue_1405BEB60* Begin() const { return reinterpret_cast<const JsonValue_1405BEB60*>(nMembers & 0xffffffffffffull); }
};

struct JsonMember_1405BEB60
{
    JsonValue_1405BEB60 name;               // 0x00
    JsonValue_1405BEB60 value;              // 0x10
};

struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    void Clear();   // 0x0000000140069EC0

    JsonValue_1405BEB60 tValue;             // 0x00
    char aHead[0x10];                       // 0x10
    char tMember[0x38];                     // 0x20
};

__forceinline void DestroyDocument_1405BEB60(Object_00000001407C68F0* pDocument)
{
    pDocument->Clear();
    sub_000000014006A120(pDocument->tMember);
}

struct String_14006BE20
{
    unsigned int nLength;                   // 0x00
    unsigned int nPad;                      // 0x04
    unsigned long long nPointer;            // 0x08 (low 48 bits, flags in top 16)
};

struct Callback_1405BEB60
{
    virtual void Slot0();
    virtual void Invoke(void** pA, void** pB);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callback_1405BEB60* Get()
    {
        return bHeap ? (Callback_1405BEB60*)(nValue & ~1ull) : (Callback_1405BEB60*)this;
    }
};

extern Tagged14005F1C0 g_0000000141A89298;   // 0x0000000141A89298

struct Context_1405BEB60
{
    char aHead[0x70];                       // 0x00
    unsigned long long pField70;            // 0x70
    char aMid[0x128 - 0x78];                // 0x78
    char volatile nState128;                // 0x128
};

struct Desc_1405BEB60
{
    int nType;                              // 0x00
    int nPad;                               // 0x04
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};

struct Arg_1405BEB60
{
    Desc_1405BEB60* pDesc;                  // 0x00
    unsigned long long aPad[1];             // 0x08
    unsigned long long nValue10;            // 0x10
};

bool sub_00000001407C8A30(Object_00000001407C68F0* pObject, void* p2, void* p3, void* p4);   // 0x00000001407C8A30
void sub_00000001406E4C00(void* p2, Object_00000001407C68F0* pObject, void* p3);   // 0x00000001406E4C00
void sub_000000014057C680(void* pObject);   // 0x000000014057C680
bool sub_000000014006BE20(const String_14006BE20* pLeft, const String_14006BE20* pRight);   // 0x000000014006BE20

// 0x00000001405BEB60
bool sub_00000001405BEB60(Handle_1405EBE50 tHandle, Arg_1405BEB60* pArg)
{
    if (pArg->pDesc->nType != 3)
    {
        sub_000000014057C680(tHandle.pRefCount);
        _InterlockedExchange8(&((Context_1405BEB60*)tHandle.pObject)->nState128, 1);
        return true;
    }

    bool bNeedRelease = true;
    {
        Object_00000001407C68F0 tDocument;
        if (!sub_00000001407C8A30(&tDocument, (void*)pArg->pDesc->pData, (void*)pArg->pDesc->nSize, (void*)((Context_1405BEB60*)tHandle.pObject)->pField70))
            goto cleanup_fail;
        bNeedRelease = false;
        sub_00000001406E4C00(tHandle.pRefCount, &tDocument, (void*)((Context_1405BEB60*)tHandle.pObject)->pField70);

        Callback_1405BEB60* pCallback = g_0000000141A89298.Get();
        if (!pCallback)
            goto cleanup_fail;

        String_14006BE20 sKey;
        sKey.nLength = 12;
        sKey.nPad = 0;
        sKey.nPointer = (unsigned long long)(const char*)"dependencies" | (0x405ull << 48);
        const JsonMember_1405BEB60* pMember = (const JsonMember_1405BEB60*)tDocument.tValue.Begin();
        const JsonMember_1405BEB60* pEnd = pMember + tDocument.tValue.nSize;
        while (pMember != pEnd)
        {
            if (sub_000000014006BE20(&sKey, (const String_14006BE20*)pMember))
            {
                if (!pMember->value.IsObject())
                    goto cleanup_fail;
                void* pA = (void*)((Context_1405BEB60*)tHandle.pObject)->pField70;
                void* pB = (void*)&pMember->value;
                pCallback->Invoke(&pA, &pB);
                goto cleanup_success;
            }
            ++pMember;
        }
        goto cleanup_success;
    cleanup_fail:
        DestroyDocument_1405BEB60(&tDocument);
        if (bNeedRelease)
            sub_000000014057C680(tHandle.pRefCount);
        goto done;
    cleanup_success:
        DestroyDocument_1405BEB60(&tDocument);
    }
done:
    _InterlockedExchange8(&((Context_1405BEB60*)tHandle.pObject)->nState128, 1);
    return true;
}

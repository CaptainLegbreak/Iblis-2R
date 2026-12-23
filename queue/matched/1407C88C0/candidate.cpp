// iblis: std:c++17
// Loads a JSON file through the resource system and hands its text to the parser; logs a missing or an empty file.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd)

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

// A loaded file: its state, text and size.
struct Resource_1407C88C0
{
    int nState;                             // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10

    int GetState() const
    {
        const int nValue = nState;
        _ReadWriteBarrier();                // an atomic load
        return nValue;
    }
};

struct Handle_1405EBE50
{
    Resource_1407C88C0* pObject;            // 0x00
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

struct Object_140066270
{
    const char* pPath;                      // 0x00
    char unk0x08[0x110];

    ~Object_140066270();   // 0x0000000140066270
};

struct Loader_1407B9990
{
    Handle_1405EBE50 LoadResource(const Object_140066270& tRequest, int nMode);   // 0x00000001407B9D60
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990

struct Object_00000001407C68F0;
bool sub_00000001407C8A30(Object_00000001407C68F0* pJson, void* pData, void* pSize, void* pPath);   // 0x00000001407C8A30
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// 0x00000001407C88C0
bool sub_00000001407C88C0(Object_00000001407C68F0* pJson, Object_140066270 tRequest)
{
    bool bResult = false;
    Handle_1405EBE50 tHandle = static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990()))->LoadResource(tRequest, 0);
    Resource_1407C88C0* pResource = tHandle.pObject;
    if (pResource->GetState() == 3)
    {
        if (!pResource->nSize)
        {
            sub_0000000140BD1C10("FJSONUtils", 4, "<>", 0, "Detected empty file: %s", tRequest.pPath);
            return false;
        }
        bResult = sub_00000001407C8A30(pJson, (void*)pResource->pData, (void*)pResource->nSize, (void*)tRequest.pPath);
    }
    else
    {
        sub_0000000140BD1C10("FJSONUtils", 4, "<>", 0, "Failed to find: %s", tRequest.pPath);
    }
    return bResult;
}

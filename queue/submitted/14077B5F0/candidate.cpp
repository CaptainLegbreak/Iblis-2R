#include <atomic>
struct Shared_00000001405A5060
{
    void* pVtbl;
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[16];                         // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
};
struct Object_14077B5F0;
struct Owner_14077B5F0;
struct Listener_14077B5F0
{
    virtual ~Listener_14077B5F0();
    virtual void OnEvent(Owner_14077B5F0* pOwner, const char* pFrom, const char* pTo, Object_14077B5F0* pObject, int nEvent);
};
struct Folder_14077B5F0
{
    char aUnknown00[0x10];
    Shared_00000001405A5060* pPath;         // 0x10

    __forceinline const char* Path() const { return pPath ? pPath->Data() : nullptr; }
};
struct Array_14077B5F0
{
    Listener_14077B5F0** pData;             // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool Empty() const { return nSize == 0; }
};
struct Owner_14077B5F0
{
    char aUnknown00[0x70];
    Array_14077B5F0 tListeners;             // 0x70
    // Tells every listener what happens to an object.
    __forceinline void Tell(const char* pFrom, const char* pTo, Object_14077B5F0* pObject, int nEvent)
    {
        const Array_14077B5F0& t = tListeners;
        for (unsigned int i = 0; i < t.nSize; ++i)
            t.pData[i]->OnEvent(this, pFrom, pTo, pObject, nEvent);
    }
};
struct Object_14077B5F0
{
    virtual ~Object_14077B5F0();
    virtual void Destroy();
    virtual void Slot2();
    virtual void Unload();
    std::atomic<int> nRefs;                 // 0x08
    char aUnknown0C[8];
    unsigned short nFlags;                  // 0x14
    char aUnknown16[0x2A];
    Owner_14077B5F0* pOwner;                        // 0x40
    Folder_14077B5F0* pFolder;                      // 0x48

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
            Destroy();
    }
};
struct Object_140EF8640;
struct Object_140EF8280;
void sub_0000000140786190(Object_140EF8640* pObject, int nFlags);   // 0x0000000140786190
void sub_0000000140786530(Object_140EF8280* pObject);   // 0x0000000140786530
void sub_000000014078C970(Folder_14077B5F0* pFolder, Object_14077B5F0* pObject);   // 0x000000014078C970

// Unloads an object that belongs to a folder, tells the owner's listeners before and after, and takes it out of both.
// 0x000000014077B5F0
void sub_000000014077B5F0(Object_14077B5F0* pObject)
{
    Owner_14077B5F0* const pOwner = pObject->pOwner;
    Folder_14077B5F0* const pFolder = pObject->pFolder;
    pObject->AddRef();
    const char* const pPath = pFolder->Path();
    sub_0000000140786190(reinterpret_cast<Object_140EF8640*>(pObject), 0);
    sub_0000000140786530(reinterpret_cast<Object_140EF8280*>(pObject));
    const bool bTell = !pOwner->tListeners.Empty();
    if (bTell)
        pOwner->Tell(pPath, pPath, pObject, 3);
    pObject->nFlags |= 0x10;
    pObject->Unload();
    pObject->nFlags &= ~4;
    if (bTell)
        pOwner->Tell(pPath, pPath, pObject, 4);
    pObject->pFolder = nullptr;
    pObject->pOwner = nullptr;
    sub_000000014078C970(pFolder, pObject);
    pObject->Release();
}

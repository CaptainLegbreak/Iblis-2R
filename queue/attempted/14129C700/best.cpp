struct Message_000000014129C700;
struct IMessage_000000014129C700
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};
struct RepeatedPtr_000000014129C700
{
    void** ppElements;
    int nCurrentSize;
    int nAllocatedSize;
    int nTotalSize;
    int size() const { return nCurrentSize; }
    const IMessage_000000014129C700& Get(int nIndex) const { return *static_cast<IMessage_000000014129C700*>(ppElements[nIndex]); }
};
struct ExtensionSet_000000014129C700;
bool sub_0000000140AAB600(const ExtensionSet_000000014129C700* pExtensions);   // 0x0000000140AAB600

template <class T>
inline bool AllAreInitialized(const T& t)
{
    for (int i = t.size(); --i >= 0;)
    {
        if (!t.Get(i).IsInitialized())
            return false;
    }
    return true;
}

struct Message_000000014129C700
{
    void* pVtbl;                                // 0x00
    char tExtensions[0x40];                     // 0x08
    RepeatedPtr_000000014129C700 tFirst;        // 0x48
    RepeatedPtr_000000014129C700 tSecond;       // 0x60
};

// Whether both repeated message fields and the extensions are initialized.
// 0x000000014129C700
bool sub_000000014129C700(const Message_000000014129C700* pThis)
{
    if (!AllAreInitialized(pThis->tFirst)) return false;
    if (!AllAreInitialized(pThis->tSecond)) return false;
    if (!sub_0000000140AAB600(reinterpret_cast<const ExtensionSet_000000014129C700*>(pThis->tExtensions))) return false;
    return true;
}

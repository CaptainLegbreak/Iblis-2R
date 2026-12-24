struct Message_0000000141217BB0;
struct IMessage_0000000141217BB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};
struct RepeatedPtr_0000000141217BB0
{
    void** ppElements;
    int nCurrentSize;
    int nAllocatedSize;
    int nTotalSize;
    int size() const { return nCurrentSize; }
    const IMessage_0000000141217BB0& Get(int nIndex) const { return *static_cast<IMessage_0000000141217BB0*>(ppElements[nIndex]); }
};
struct ExtensionSet_0000000141217BB0;
bool sub_0000000140A317B0(void* pExtensions);   // 0x0000000140A317B0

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

struct Message_0000000141217BB0
{
    void* pVtbl;                                // 0x00
    char tExtensions[0x40];                     // 0x08
    RepeatedPtr_0000000141217BB0 tFirst;        // 0x48
    RepeatedPtr_0000000141217BB0 tSecond;       // 0x60
};

// Whether both repeated message fields and the extensions are initialized.
// 0x0000000141217BB0
bool sub_0000000141217BB0(const Message_0000000141217BB0* pThis)
{
    if (!AllAreInitialized(pThis->tFirst)) return false;
    if (!AllAreInitialized(pThis->tSecond)) return false;
    if (!sub_0000000140A317B0(const_cast<void*>(reinterpret_cast<const void*>(pThis->tExtensions)))) return false;
    return true;
}

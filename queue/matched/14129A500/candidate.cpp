// 0x000000014129A500  lane 2r-djd1
// Protobuf IsInitialized: the required message field 1 must be set and initialized, and message field 3 (has bit 2)
// must be initialized when set; an unset field reads the default instance's.
class Message_14129A500
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual bool IsInitialized() const;     // 0x20
};

struct Object_14129A500
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    volatile unsigned aHasBits[1];          // 0x10, volatile: each has-bit test reloads the word, as the original does
    int nCachedSize;                        // 0x14
    Message_14129A500* pFirst;              // 0x18
    Message_14129A500* pSecond;             // 0x20

    const Message_14129A500& first() const;
    const Message_14129A500& second() const;
};

extern Object_14129A500* g_0000000141E10438;   // 0x0000000141E10438

inline const Message_14129A500& Object_14129A500::first() const
{
    return pFirst != nullptr ? *pFirst : *g_0000000141E10438->pFirst;
}

inline const Message_14129A500& Object_14129A500::second() const
{
    return pSecond != nullptr ? *pSecond : *g_0000000141E10438->pSecond;
}

// 0x000000014129A500
bool sub_000000014129A500(const Object_14129A500* pObject)
{
    if (!(pObject->aHasBits[0] & 1)) return false;

    if (!pObject->first().IsInitialized()) return false;
    if ((unsigned char)(pObject->aHasBits[0] >> 2) & 1)
    {
        if (!pObject->second().IsInitialized()) return false;
    }
    return true;
}

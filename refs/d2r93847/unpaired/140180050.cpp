// DamageCallbackStorage destructor (out of line): destroys the held callback object (tagged heap pointer or the
// inline storage) and resets the storage. From the verified inline form in 0x14045D9B0.

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackObject* GetObject()
    {
        if (aInlineData[0] & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();   // 0x000000014007F5F0
    ~DamageCallbackStorage();
};

// 0x0000000140180050
DamageCallbackStorage::~DamageCallbackStorage()
{
    if (auto* pObject = GetObject())
    {
        pObject->~DamageCallbackObject();
        Reset();
    }
}

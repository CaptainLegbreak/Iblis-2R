// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_1402CA6E0;
void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue);   // 0x00000001402CA6E0
struct Node_141537930;
struct Iterator_141537930
{
    Node_141537930* pNode;

    Iterator_141537930() : pNode(nullptr) {}
    explicit Iterator_141537930(Node_141537930* p) : pNode(p) {}
};
Iterator_141537930* sub_0000000141537930(Iterator_141537930* pThis);   // 0x0000000141537930

// JsonCpp.
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
struct ObjectValues
{
    Node_141537930** ppHead;                // the head node, whose first member is the leftmost node

    Iterator_141537930 begin() const { return Iterator_141537930(*ppHead); }
    Iterator_141537930 end() const { return Iterator_141537930((Node_141537930*)ppHead); }
};
class ValueIterator
{
public:
    ValueIterator() : tCurrent(), bIsNull(true) {}
    explicit ValueIterator(const Iterator_141537930& t) : tCurrent(t), bIsNull(false) {}
    ValueIterator& operator++() { sub_0000000141537930(&tCurrent); return *this; }
    bool isEqual(const ValueIterator& other) const
    {
        if (bIsNull)
            return other.bIsNull;
        return tCurrent.pNode == other.tCurrent.pNode;
    }
    bool operator!=(const ValueIterator& other) const { return !isEqual(other); }
    const class JsonValue_14136C180& operator*() const;

    Iterator_141537930 tCurrent;            // 0x00
    bool bIsNull;                           // 0x08
};
class JsonValue_14136C180
{
public:
    JsonValue_14136C180(const JsonValue_14136C180& other);   // 0x0000000141536730
    ~JsonValue_14136C180();   // 0x00000001415369E0
    const JsonValue_14136C180& operator[](const char* key) const;   // 0x00000001415374F0
    ValueType type() const { return (ValueType)type_; }
    bool isArray() const { return type() == nullValue || type() == arrayValue; }
    bool isString() const { return type() == stringValue; }
    const char* asCString() const { return value_.string_; }
    ValueIterator begin() const
    {
        switch (type())
        {
        case arrayValue:
        case objectValue:
            if (value_.map_)
                return ValueIterator(value_.map_->begin());
            break;
        default:
            break;
        }
        return ValueIterator();
    }
    ValueIterator end() const
    {
        switch (type())
        {
        case arrayValue:
        case objectValue:
            if (value_.map_)
                return ValueIterator(value_.map_->end());
            break;
        default:
            break;
        }
        return ValueIterator();
    }

private:
    union ValueHolder
    {
        int int_;
        char* string_;
        ObjectValues* map_;
    } value_;                               // 0x00
    long long type_ : 8;                    // 0x08
    long long allocated_ : 1;
    void* comments_;                        // 0x10
};
inline const JsonValue_14136C180& ValueIterator::operator*() const { return *(const JsonValue_14136C180*)((const char*)tCurrent.pNode + 0x30); }

// The texts of a list.
struct Texts
{
    const char** pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: not on the heap

    __forceinline Texts() { pData = nullptr; nCount = 0; nCapacity = 0; }
    __forceinline ~Texts()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pData);
    }
};
struct IListener
{
    virtual void Slot0();
    virtual void OnError(unsigned long long nId, unsigned long long nError, const char* szText);
    virtual void OnInstalledLocales(unsigned long long nId, const char** ppLocales, int nLocales);
    virtual void OnDisplayLocales(unsigned long long nId, const char** ppLocales, int nLocales);
};
struct Session
{
    char a00[0x20];
    IListener tListener;                    // 0x20
    char a28[0x50 - 0x28];
    bool bWaiting;                          // 0x50
};
struct OnLocales
{
    Session* pSession;                      // 0x00
    unsigned long long nId;                 // 0x08

    void Invoke(unsigned long long nError, const JsonValue_14136C180& tAnswer) const;
};

// The answer to a question for the installed locales: hands their names on, or an error.
// 0x0000000141368F60
void OnLocales::Invoke(unsigned long long nError, const JsonValue_14136C180& tAnswer) const
{
    pSession->bWaiting = false;
    if (nError)
    {
        pSession->tListener.OnError(nId, nError, "");
        return;
    }
    // Non-original: a block that is left by return, so that the call above can end the function.
    for (;;)
    {
        const JsonValue_14136C180 tLocales = tAnswer["installed_locales"];
        if (!tLocales.isArray())
        {
            pSession->tListener.OnError(nId, 0xA00000009ull, "");
            return;
        }
        Texts tNames;
        for (ValueIterator it = tLocales.begin(), tEnd = tLocales.end(); it != tEnd; ++it)
        {
            if (!(*it).isString())
            {
                pSession->tListener.OnError(nId, 0xA00000009ull, "");
                return;
            }
            const char* const szName = (*it).asCString();
            sub_00000001402CA6E0((Array_1402CA6E0*)&tNames, (void* const&)szName);
        }
        pSession->tListener.OnInstalledLocales(nId, tNames.pData, (int)tNames.nCount);
        return;
    }
}

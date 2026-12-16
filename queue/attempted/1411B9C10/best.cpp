// iblis: std:c++17
// Generated protobuf 2.6 Clear(): an optional sub-message and an optional string, then the presence bits and unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString
{
    char* pData;               // +0x00
    unsigned long long nSize;  // +0x08

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline const ProtoString& GetEmptyStringAlreadyInited()
{
    return *g_0000000141DEAF58;
}

struct UnknownField
{
    void Delete();   // 0x0000000140A7D770
    char unk0x00[0x10];
};

struct UnknownFieldVector
{
    UnknownField* pData;       // +0x00
    unsigned long long nSize;  // +0x08

    unsigned long long size() const { return nSize; }
    UnknownField& operator[](unsigned long long nIndex) { return pData[nIndex]; }
    void clear() { nSize = 0; }
};

struct UnknownFieldSet
{
    UnknownFieldVector* fields_;

    void ClearFallback()
    {
        for (int i = 0; i < fields_->size(); i++)
            (*fields_)[i].Delete();
        fields_->clear();
    }

    void Clear()
    {
        if (fields_ != nullptr)
            ClearFallback();
    }
};

struct sub_00000001411775B0_Message
{
    void Clear();   // 0x00000001411775B0
};

struct sub_00000001411B9C10_Message
{
    void* pVtbl;                              // +0x00
    UnknownFieldSet _unknown_fields_;         // +0x08
    unsigned int _has_bits_[1];               // +0x10
    int _cached_size_;                        // +0x14
    sub_00000001411775B0_Message* sub_;       // +0x18
    ProtoString* name_;                       // +0x20

    bool has_sub() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    bool has_name() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    void Clear();
};

// 0x00000001411B9C10
void sub_00000001411B9C10_Message::Clear()
{
    if (_has_bits_[0 / 32] & 3)
    {
        if (has_sub())
        {
            if (sub_ != nullptr)
                sub_->Clear();
        }
        if (has_name())
        {
            if (name_ != &GetEmptyStringAlreadyInited())
                name_->clear();
        }
    }
    memset(_has_bits_, 0, sizeof(_has_bits_));
    mutable_unknown_fields()->Clear();
}

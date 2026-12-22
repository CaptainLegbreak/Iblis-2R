struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Blizzard's string: text, length, capacity (top bit: the text is in the local buffer), local buffer.
struct Text_141379330
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[16];                   // 0x18

};

// A network address: kind 2 is an IPv4 address with a port.
struct Address_141379330
{
    int nKind;                          // 0x00
    char a04[0x30];
    unsigned short nPort;               // 0x34

    unsigned int GetAddress() const;               // 0x00000001413465A0
    Text_141379330 ToString() const;            // 0x00000001413463A0
};

unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860

inline unsigned long long fmix64(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}

struct AddressHash_141379330
{
    unsigned long long operator()(const Address_141379330& tAddress) const;
};

// Hashes an address: an IPv4 address and port through MurmurHash3's finaliser, anything else by its text.
// 0x0000000141379330
unsigned long long AddressHash_141379330::operator()(const Address_141379330& tAddress) const
{
    if (tAddress.nKind == 2)
        return fmix64(((unsigned long long)tAddress.GetAddress() << 16) | tAddress.nPort);
    Text_141379330 tText = tAddress.ToString();
    // non-original: the destructor's free, written out with the text pointer read once, as retail's whole-program
    // optimisation (which sees that the hash writes no memory) leaves it
    char* pData = tText.pData;
    unsigned long long nHash = sub_0000000140064860(pData, tText.nSize);
    if (!(tText.nCapacity & 0x8000000000000000ull))
        sub_0000000140BB4BD0()->Free(pData);
    return nHash;
}

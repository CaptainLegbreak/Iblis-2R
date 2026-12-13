extern "C" unsigned short __cdecl _byteswap_ushort(unsigned short nValue);
#pragma intrinsic(_byteswap_ushort)

class Channel_14143B320
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual bool IsClosed();    // 0x58

    unsigned long long Check(const unsigned char* pData, unsigned long long nSize, unsigned long long nResult);
};

// Length of the complete record at pData (5-byte header, big-endian body length at +3), or 0 when it is not all there.
inline unsigned long long RecordLength_14143B320(const unsigned char* pData, unsigned long long nSize)
{
    if (nSize < 5)
        return 0;
    unsigned short nBody = _byteswap_ushort(*(const unsigned short*)(pData + 3));
    unsigned long long nTotal = nBody + 5ull;
    return nTotal <= nSize ? nTotal : 0;
}

// Returns nResult while the channel is open and no complete record is waiting in the buffer, else 0.
// 0x000000014143B320
unsigned long long Channel_14143B320::Check(const unsigned char* pData, unsigned long long nSize, unsigned long long nResult)
{
    if (IsClosed())
        return 0;
    if (RecordLength_14143B320(pData, nSize))
        return 0;
    return nResult;
}

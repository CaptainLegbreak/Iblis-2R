struct ErrorInfo_0000000140A2C2B0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_0000000140A2C2B0() : nKind(0), nFlag(0), nValue(0) {}
};

struct Range_140A2ACA0 { unsigned long long nBegin, nEnd; };

// ID3D12Resource, up to Map.
struct Resource_140A2ACA0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual int Map(unsigned int nSubresource, const Range_140A2ACA0* pReadRange, void** ppData);   // 0x40
};

struct Buffer_140A2ACA0
{
    void* p00;
    Resource_140A2ACA0* pResource;          // 0x08
};

struct Device_0000000140A2ACA0
{
    ErrorInfo_0000000140A2C2B0 sub_0000000140A222E0(int hr);   // 0x0000000140A222E0
    ErrorInfo_0000000140A2C2B0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2C2B0 tInfo, const char* szWhat);   // 0x0000000140A15620
    void* Map(Buffer_140A2ACA0* pBuffer, unsigned int nOffset, unsigned int nReadSize);
};

// pm_dx12::Device::Map: maps a buffer and returns the address of an offset in it. The range the CPU will read is given
// only when there is one.
// 0x0000000140A2ACA0
void* Device_0000000140A2ACA0::Map(Buffer_140A2ACA0* pBuffer, unsigned int nOffset, unsigned int nReadSize)
{
    Range_140A2ACA0 tRange = { nOffset, nOffset + nReadSize };
    void* pData = nullptr;
    int hr = pBuffer->pResource->Map(0, nReadSize ? &tRange : nullptr, &pData);
    if (hr >= 0)
        return (char*)pData + nOffset;
    sub_0000000140A15620(2, "pm_dx12::Device::Map", sub_0000000140A222E0(hr), "Map Failed");
    return nullptr;
}

struct ErrorInfo_00000001409B96A0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_00000001409B96A0() : nKind(0), nFlag(0), nValue(0) {}
};

struct Range_1409B8090 { unsigned long long nBegin, nEnd; };

// ID3D12Resource, up to Map.
struct Resource_1409B8090
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual int Map(unsigned int nSubresource, const Range_1409B8090* pReadRange, void** ppData);   // 0x40
};

struct Buffer_1409B8090
{
    void* p00;
    Resource_1409B8090* pResource;          // 0x08
};

struct Device_00000001409B8090
{
    ErrorInfo_00000001409B96A0 sub_00000001409AF6D0(int hr);   // 0x00000001409AF6D0
    ErrorInfo_00000001409B96A0 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409B96A0 tInfo, const char* szWhat);   // 0x00000001409A2A10
    void* Map(Buffer_1409B8090* pBuffer, unsigned int nOffset, unsigned int nReadSize);
};

// pm_dx12::Device::Map: maps a buffer and returns the address of an offset in it. The range the CPU will read is given
// only when there is one.
// 0x00000001409B8090
void* Device_00000001409B8090::Map(Buffer_1409B8090* pBuffer, unsigned int nOffset, unsigned int nReadSize)
{
    Range_1409B8090 tRange = { nOffset, nOffset + nReadSize };
    void* pData = nullptr;
    int hr = pBuffer->pResource->Map(0, nReadSize ? &tRange : nullptr, &pData);
    if (hr >= 0)
        return (char*)pData + nOffset;
    sub_00000001409A2A10(2, "pm_dx12::Device::Map", sub_00000001409AF6D0(hr), "Map Failed");
    return nullptr;
}

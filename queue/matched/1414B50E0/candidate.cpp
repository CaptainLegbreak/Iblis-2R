extern "C" void* memset(void*, int, unsigned long long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" unsigned char __stdcall HidD_GetFeature(void* hDevice, void* pBuffer, unsigned long nLength);   // 0x0000000141517014

bool sub_00000001414B1550(unsigned short nVendorId, unsigned short nProductId, int nVersion);   // 0x00000001414B1550
bool sub_00000001414B14F0(unsigned short vendorId, unsigned short productId);   // 0x00000001414B14F0
bool sub_00000001414B7580(unsigned char nSeed, const unsigned char* pData, int nSize);   // 0x00000001414B7580

struct Pad_1414B50E0
{
    char unk0x00[0x10];
    void* hDevice;                          // 0x10
    char unk0x18[8];
    unsigned short nVendorId;               // 0x20
    unsigned short nProductId;              // 0x22
    int nVersion;                           // 0x24
};
void sub_00000001414B6C40(Pad_1414B50E0* pPad, unsigned char* pReport);   // 0x00000001414B6C40

inline int GetFeature(void* hDevice, unsigned char* pReport, unsigned char nId, unsigned int nSize)
{
    pReport[0] = nId;
    bool bRead = HidD_GetFeature(hDevice, pReport, nSize);
    int nResult = bRead ? 0 : 0x8001002B;
    if (!bRead)
        GetLastError();
    return nResult;
}

// Reads the controller's calibration report into the buffer and applies it. Reports read over Bluetooth carry a checksum.
// Returns 0, or -1 when the report could not be read.
// 0x00000001414B50E0
int sub_00000001414B50E0(Pad_1414B50E0* pPad, unsigned char* pReport, unsigned int nSize, bool bBluetooth)
{
    int nResult = 0;
    if (sub_00000001414B1550(pPad->nVendorId, pPad->nProductId, pPad->nVersion))
    {
        memset(pReport, 0, nSize);
        int nError;
        if (bBluetooth)
        {
            nError = GetFeature(pPad->hDevice, pReport, 6, 0x35);
        }
        else
        {
            nError = GetFeature(pPad->hDevice, pReport, 0xA3, 0x31);
        }
        if (nError == 0)
        {
            if (bBluetooth && sub_00000001414B7580(0xA3, pReport, 0x35))
                return -1;
            sub_00000001414B6C40(pPad, pReport);
        }
        else
        {
            GetLastError();
            nResult = -1;
        }
    }
    else if (sub_00000001414B14F0(pPad->nVendorId, pPad->nProductId))
    {
        memset(pReport, 0, nSize);
        if (GetFeature(pPad->hDevice, pReport, 0x20, 0x40) == 0)
        {
            if (bBluetooth && sub_00000001414B7580(0xA3, pReport, 0x35))
                return -1;
            sub_00000001414B6C40(pPad, pReport);
        }
        else
        {
            GetLastError();
            nResult = -1;
        }
    }
    return nResult;
}

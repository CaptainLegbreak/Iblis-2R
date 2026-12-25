bool sub_00000001414B1550(unsigned short nVendorId, unsigned short nProductId, int nVersion);   // 0x00000001414B1550
bool sub_00000001414B14F0(unsigned short vendorId, unsigned short productId);   // 0x00000001414B14F0

// HIDP_VALUE_CAPS
struct ValueCaps_1414B2CD0
{
    unsigned short UsagePage;               // 0x00
    unsigned char ReportID;                 // 0x02
    char unk0x03[0x14 - 0x03];
    unsigned short ReportCount;             // 0x14
    char unk0x16[0x38 - 0x16];
    unsigned short Usage;                   // 0x38  NotRange.Usage
    char unk0x3A[0x48 - 0x3A];
};

struct Device_1414B2CD0
{
    char unk0x00[0x20];
    unsigned short nVendorId;               // 0x20
    unsigned short nProductId;              // 0x22
    int nVersion;                           // 0x24
};

inline bool HasReport_1414B2CD0(const ValueCaps_1414B2CD0* pCaps, int nCaps, unsigned short nUsagePage, unsigned short nUsage, unsigned short nReportCount, unsigned char nReportId)
{
    for (int i = 0; i < nCaps; ++i)
    {
        if (pCaps[i].UsagePage == nUsagePage && pCaps[i].Usage == nUsage && pCaps[i].ReportCount == nReportCount && pCaps[i].ReportID == nReportId)
            return true;
    }
    return false;
}

inline bool HasValue_1414B2CD0(const ValueCaps_1414B2CD0* pCaps, unsigned short nCaps, unsigned short nUsagePage, unsigned short nUsage, unsigned short nReportCount)
{
    for (long long i = 0; i < nCaps; ++i)
    {
        if (pCaps[i].UsagePage == nUsagePage && pCaps[i].Usage == nUsage && pCaps[i].ReportCount == nReportCount)
            return true;
    }
    return false;
}

// Checks a Sony controller's HID value caps for the vendor reports its protocol needs: 0 when they fit (or the device
// is not one of these controllers), -1 when they do not.
// 0x00000001414B2CD0
int sub_00000001414B2CD0(Device_1414B2CD0* pDevice, const ValueCaps_1414B2CD0* pCaps, unsigned short nCaps)
{
    int nResult = 0;
    if (sub_00000001414B1550(pDevice->nVendorId, pDevice->nProductId, pDevice->nVersion))
    {
        if (pDevice->nVersion < 0x13)
            return -1;
        bool bHasA = HasReport_1414B2CD0(pCaps, nCaps, 0xFF04, 0x27, 0x34, 6);
        bool bHasB = HasReport_1414B2CD0(pCaps, nCaps, 0xFF80, 0x43, 0x30, 0xA3);
if ((int)(long long)bHasB) { for (int nOnce = 1; nOnce < 2; ++nOnce) { } }
        if (!bHasB && !bHasA)
            return -1;
        if (bHasA == true)
            return -1;
        bool bHasC = HasValue_1414B2CD0(pCaps, nCaps, 0xFF02, 0x22, 0x16);
        nResult = bHasA;
    }
    else if (sub_00000001414B14F0(pDevice->nVendorId, pDevice->nProductId))
    {
        if (!HasReport_1414B2CD0(pCaps, nCaps, 0xFF00, 0x26, 0x3F, 0x20))
            return -1;
    }
    return nResult;
}

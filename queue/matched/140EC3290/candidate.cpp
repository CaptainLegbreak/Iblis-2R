struct Store_140EBFEF0;
void sub_0000000140EBFEF0(Store_140EBFEF0* pStore);   // 0x0000000140EBFEF0
struct Store_140EC00E0;
void sub_0000000140EC00E0(Store_140EC00E0* pStore);   // 0x0000000140EC00E0
struct Store_140EC02D0;
void sub_0000000140EC02D0(Store_140EC02D0* pStore);   // 0x0000000140EC02D0
struct Store_140EC04C0;
void sub_0000000140EC04C0(Store_140EC04C0* pStore);   // 0x0000000140EC04C0
struct Store_140EC06A0;
void sub_0000000140EC06A0(Store_140EC06A0* pStore);   // 0x0000000140EC06A0
struct Store_140EC0880;
void sub_0000000140EC0880(Store_140EC0880* pStore);   // 0x0000000140EC0880
struct Store_140EC0A60;
void sub_0000000140EC0A60(Store_140EC0A60* pStore);   // 0x0000000140EC0A60
struct Store_140EC0C50;
void sub_0000000140EC0C50(Store_140EC0C50* pStore);   // 0x0000000140EC0C50
struct Store_140EC0E40;
void sub_0000000140EC0E40(Store_140EC0E40* pStore);   // 0x0000000140EC0E40
struct Store_140EC1030;
void sub_0000000140EC1030(Store_140EC1030* pStore);   // 0x0000000140EC1030

// Tears down the ten tables of this set, last table first.
// 0x0000000140EC3290
void* sub_0000000140EC3290(void* pThis)
{
    sub_0000000140EBFEF0((Store_140EBFEF0*)(reinterpret_cast<char*>(pThis) + 0x5a770));
    sub_0000000140EC00E0((Store_140EC00E0*)(reinterpret_cast<char*>(pThis) + 0x50600));
    sub_0000000140EC02D0((Store_140EC02D0*)(reinterpret_cast<char*>(pThis) + 0x46490));
    sub_0000000140EC04C0((Store_140EC04C0*)(reinterpret_cast<char*>(pThis) + 0x3eb20));
    sub_0000000140EC06A0((Store_140EC06A0*)(reinterpret_cast<char*>(pThis) + 0x3b230));
    sub_0000000140EC0880((Store_140EC0880*)(reinterpret_cast<char*>(pThis) + 0x35d40));
    sub_0000000140EC0A60((Store_140EC0A60*)(reinterpret_cast<char*>(pThis) + 0x30c50));
    sub_0000000140EC0C50((Store_140EC0C50*)(reinterpret_cast<char*>(pThis) + 0x16ae0));
    sub_0000000140EC0E40((Store_140EC0E40*)(reinterpret_cast<char*>(pThis) + 0xc170));
    sub_0000000140EC1030((Store_140EC1030*)pThis);
    return pThis;
}

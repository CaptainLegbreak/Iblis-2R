struct Pool_14051F3D0 { char pad[0x50]; char aData[1]; };
struct Range_1407FD2F0 { void* pFirst; char* pSecond; Range_1407FD2F0(void* a, char* b) : pFirst(a), pSecond(b) {} };
struct Registry_14051F3D0 { 
    Pool_14051F3D0& Assure();   // 0x000000014051F3D0
Range_1407FD2F0 GetRange(); };

// 0x00000001407FD2F0
Range_1407FD2F0 Registry_14051F3D0::GetRange()
{
    char* pData = (&this->Assure())->aData;
    return Range_1407FD2F0(nullptr, pData);
}

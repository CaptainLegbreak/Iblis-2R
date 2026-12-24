struct Pool_140537A00 { char pad[0x50]; char aData[1]; };
struct Range_1407FECC0 { void* pFirst; char* pSecond; Range_1407FECC0(void* a, char* b) : pFirst(a), pSecond(b) {} };
struct Registry_140537A00 { 
    Pool_140537A00& Assure();   // 0x0000000140537A00
Range_1407FECC0 GetRange(); };

// 0x00000001407FECC0
Range_1407FECC0 Registry_140537A00::GetRange()
{
    char* pData = (&this->Assure())->aData;
    return Range_1407FECC0(nullptr, pData);
}

struct Pool_1405A6330 { char pad[0x50]; char aData[1]; };
struct Range_14086FF00 { void* pFirst; char* pSecond; Range_14086FF00(void* a, char* b) : pFirst(a), pSecond(b) {} };
struct Registry_1405A6330 { 
    Pool_1405A6330& Assure();   // 0x00000001405A6330
Range_14086FF00 GetRange(); };

// 0x000000014086FF00
Range_14086FF00 Registry_1405A6330::GetRange()
{
    char* pData = (&this->Assure())->aData;
    return Range_14086FF00(nullptr, pData);
}

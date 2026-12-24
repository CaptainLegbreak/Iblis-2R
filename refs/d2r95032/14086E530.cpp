struct Pool_1401B15C0 { char pad[0x50]; char aData[1]; };
struct Range_14086E530 { void* pFirst; char* pSecond; Range_14086E530(void* a, char* b) : pFirst(a), pSecond(b) {} };
struct Registry_1401B15C0 { 
    Pool_1401B15C0& sub_000000014058DDA0();   // 0x000000014058DDA0
Range_14086E530 GetRange(); };

// 0x000000014086E530
Range_14086E530 Registry_1401B15C0::GetRange()
{
    char* pData = (&this->sub_000000014058DDA0())->aData;
    return Range_14086E530(nullptr, pData);
}

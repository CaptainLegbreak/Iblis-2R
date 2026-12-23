struct Target_14086FF00 { char pad[0x50]; char aData[1]; };
struct Range_14086FF00 { void* pFirst; char* pSecond; Range_14086FF00(void* a, char* b) : pFirst(a), pSecond(b) {} };
struct Obj_14086FF00 { Range_14086FF00 GetRange(); };
Target_14086FF00* Assure(Obj_14086FF00* pObj); // 0x00000001405A6330

// 0x000000014086FF00
Range_14086FF00 Obj_14086FF00::GetRange()
{
    char* pData = Assure(this)->aData;
    return Range_14086FF00(nullptr, pData);
}

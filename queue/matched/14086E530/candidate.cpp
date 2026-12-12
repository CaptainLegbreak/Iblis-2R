struct Target_14086E530 { char pad[0x50]; char aData[1]; };
struct Range_14086E530 { void* pFirst; char* pSecond; Range_14086E530(void* a, char* b) : pFirst(a), pSecond(b) {} };
struct Obj_14086E530 { Range_14086E530 GetRange(); };
Target_14086E530* sub_000000014058DDA0(Obj_14086E530* pObj); // 0x000000014058DDA0

// 0x000000014086E530
Range_14086E530 Obj_14086E530::GetRange()
{
    char* pData = sub_000000014058DDA0(this)->aData;
    return Range_14086E530(nullptr, pData);
}

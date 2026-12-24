struct Vector_140819D00
{
    void PushBack(const int& nValue);   // 0x0000000140819D00
};

struct Obj_1407E3EE0 { char pad[0x80]; char list[8]; };

// 0x00000001407E3EE0
Obj_1407E3EE0* sub_00000001407E3EE0(Obj_1407E3EE0* p, int nValue)
{
    ((Vector_140819D00*)(p->list))->PushBack(*(const int*)(&nValue));
    return p;
}

struct Vector_14088B100
{
    void PushBack(const int& nValue);   // 0x000000014088B100
};

struct Obj_140855090 { char pad[0x80]; char list[8]; };

// 0x0000000140855090
Obj_140855090* sub_0000000140855090(Obj_140855090* p, int nValue)
{
    ((Vector_14088B100*)(p->list))->PushBack(*(const int*)(&nValue));
    return p;
}

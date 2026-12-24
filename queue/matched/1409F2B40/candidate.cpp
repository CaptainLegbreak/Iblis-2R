struct sub_00000001409F2B40Strc
{
    void* p0;
    void* p8;
};

void* sub_00000001409F2D90(void* a, void* b);   // 0x00000001409F2D90

// 0x00000001409F2B40
void* sub_00000001409F2B40(sub_00000001409F2B40Strc* p, void* a)
{
    return sub_00000001409F2D90(a, p->p8);
}

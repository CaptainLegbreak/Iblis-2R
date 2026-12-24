struct Text_1412B99C0;
struct Queue_1412B99C0
{
    void Push(const Text_1412B99C0& tText);   // 0x00000001412B99C0
};

// 0x00000001412BA050
void sub_00000001412BA050(char* p1, void* p2, void* p3)
{
    ((Queue_1412B99C0*)(p1 + 0x28))->Push(*(const Text_1412B99C0*)p3);
}

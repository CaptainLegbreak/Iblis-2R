struct Text_141340460;
struct Queue_141340460
{
    void Push(const Text_141340460& tText);   // 0x0000000141340460
};

// 0x0000000141340AF0
void sub_0000000141340AF0(char* p1, void* p2, void* p3)
{
    ((Queue_141340460*)(p1 + 0x28))->Push(*(const Text_141340460*)p3);
}

class Buffer_140674F20
{
public:
    void sub_0000000140663BF0(void* pSource, int nFlags);   // 0x0000000140663BF0
};

class Widget_140674F20
{
public:
    char pad000[0x88];                  // 0x000
    Buffer_140674F20* pActive;          // 0x088
    char pad090[0x78];                  // 0x090
    void* pSource;                      // 0x108
    void* pPending;                     // 0x110
    char pad118[0x18];                  // 0x118
    Buffer_140674F20 tBuffer;           // 0x130

    void sub_000000014066BB00();   // 0x000000014066BB00
    void sub_0000000140674F20();
};

// Loads the pending source into the buffer, makes it active and refreshes.
// 0x0000000140674F20
void Widget_140674F20::sub_0000000140674F20()
{
    if (pPending == nullptr)
        return;
    tBuffer.sub_0000000140663BF0(pSource, 0);
    pActive = &tBuffer;
    sub_000000014066BB00();
}

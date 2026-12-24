class Buffer_140605670
{
public:
    void sub_00000001405F42B0(void* pSource, int nFlags);   // 0x00000001405F42B0
};

class Widget_140605670
{
public:
    char pad000[0x88];                  // 0x000
    Buffer_140605670* pActive;          // 0x088
    char pad090[0x78];                  // 0x090
    void* pSource;                      // 0x108
    void* pPending;                     // 0x110
    char pad118[0x18];                  // 0x118
    Buffer_140605670 tBuffer;           // 0x130

    void sub_00000001405FC1C0();   // 0x00000001405FC1C0
    void sub_0000000140605670();
};

// Loads the pending source into the buffer, makes it active and refreshes.
// 0x0000000140605670
void Widget_140605670::sub_0000000140605670()
{
    if (pPending == nullptr)
        return;
    tBuffer.sub_00000001405F42B0(pSource, 0);
    pActive = &tBuffer;
    sub_00000001405FC1C0();
}

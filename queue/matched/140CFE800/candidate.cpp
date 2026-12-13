struct sub_0000000140CFE800_Widget;
struct sub_0000000140CFE800_Event { unsigned long long id; };
extern const char g_000000014171CE51[]; // 0x14171CE51
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_0000000140CFE850(sub_0000000140CFE800_Widget*, sub_0000000140CFE800_Event*); // 0x140CFE850
void sub_0000000140CFF4D0(sub_0000000140CFE800_Widget*, sub_0000000140CFE800_Event*); // 0x140CFF4D0

// 0x0000000140CFE800
void sub_0000000140CFE800(sub_0000000140CFE800_Widget* panel, sub_0000000140CFE800_Event* event)
{
    if (event->id == sub_00000001400649B0(g_000000014171CE51, 12638231181020770436ULL))
        sub_0000000140CFE850(panel, event);
    else
        sub_0000000140CFF4D0(panel, event);
}

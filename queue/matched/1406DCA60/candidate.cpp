struct Registry_140828A30;
void sub_00000001406DCA90(Registry_140828A30* pRegistry, unsigned int nEntity);   // 0x00000001406DCA90
void sub_000000014055C6D0(Registry_140828A30* pRegistry, unsigned int nEntity);   // 0x000000014055C6D0

// 0x00000001406DCA60
void sub_00000001406DCA60(void* p, int n)
{
    sub_00000001406DCA90((Registry_140828A30*)p, n);
    sub_000000014055C6D0((Registry_140828A30*)p, n);
}

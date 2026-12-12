// Dispatches a packed handle (table index in the low four bits, id above) to its table's handler.

struct Table;
void sub_00000001405F8BC0(Table* pTable, unsigned short nId);   // 0x00000001405F8BC0
extern Table* g_0000000141E16190[16];   // 0x0000000141E16190

// 0x000000014051F520
void sub_000000014051F520(unsigned int* pHandle)
{
    if (*pHandle >> 4)
    {
        sub_00000001405F8BC0(g_0000000141E16190[*pHandle & 0xF], (unsigned short)(*pHandle >> 4));
    }
}

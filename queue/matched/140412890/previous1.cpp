struct Unit;
struct QuestData {
    unsigned char reserved[64];
    void* context;
    bool eligible;
};
int GetProgress(Unit*, void*); // 0x1402CADB0

// 0x140412890
void sub_0000000140412890(void*, Unit* player, QuestData* data)
{
    if (data->context && GetProgress(player, data->context) < 12)
        data->eligible = true;
}

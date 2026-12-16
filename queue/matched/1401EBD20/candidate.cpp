struct Widget
{
    char _unk0x000[0x168];
    Widget* selected;                                // +0x168
    Widget* pSelected0x170;                          // +0x170
};

bool sub_00000001401EA0F0(Widget* root);             // 0x00000001401EA0F0
bool sub_00000001401EBB30(Widget* root);             // 0x00000001401EBB30

template <class T>
struct Optional_1401EBD20
{
    T value;
    bool bHasValue;

    void Assign(T newValue)
    {
        if (bHasValue)
            value = newValue;
        else
        {
            value = newValue;
            bHasValue = true;
        }
    }
};

extern Optional_1401EBD20<int> g_0000000141E14C08;                    // 0x0000000141E14C08
extern Optional_1401EBD20<Widget*> g_0000000141E14C10;     // 0x0000000141E14C10
extern Optional_1401EBD20<Widget*> g_0000000141E14C20;     // 0x0000000141E14C20
extern Optional_1401EBD20<bool> g_0000000141E14C30;                   // 0x0000000141E14C30

// Stores the widget's current state into the cached optional globals.
// 0x00000001401EBD20
void sub_00000001401EBD20(Widget* root)
{
    g_0000000141E14C08.Assign(sub_00000001401EA0F0(root));
    g_0000000141E14C30.Assign(sub_00000001401EBB30(root));
    g_0000000141E14C10.Assign(root->selected);
    g_0000000141E14C20.Assign(root->pSelected0x170);
}

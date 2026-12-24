struct Widget
{
    char _unk0x000[0x168];
    Widget* selected;                                // +0x168
    Widget* pSelected0x170;                          // +0x170
};

bool sub_00000001401A79E0(Widget* root);             // 0x00000001401A79E0
bool sub_00000001401A9560(Widget* root);             // 0x00000001401A9560

template <class T>
struct Optional_1401A9750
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

extern Optional_1401A9750<int> g_0000000141D25988;                    // 0x0000000141D25988
extern Optional_1401A9750<Widget*> g_0000000141D25990;     // 0x0000000141D25990
extern Optional_1401A9750<Widget*> g_0000000141D259A0;     // 0x0000000141D259A0
extern Optional_1401A9750<bool> g_0000000141D259B0;                   // 0x0000000141D259B0

// Stores the widget's current state into the cached optional globals.
// 0x00000001401A9750
void sub_00000001401A9750(Widget* root)
{
    g_0000000141D25988.Assign(sub_00000001401A79E0(root));
    g_0000000141D259B0.Assign(sub_00000001401A9560(root));
    g_0000000141D25990.Assign(root->selected);
    g_0000000141D259A0.Assign(root->pSelected0x170);
}

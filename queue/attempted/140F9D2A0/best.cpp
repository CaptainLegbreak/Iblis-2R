struct D2Object140F9D2A0Strc
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Virtual04(); virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07();
    virtual void Virtual08(); virtual void Virtual09(); virtual void Virtual0A(); virtual void Virtual0B();
    virtual void Virtual0C(); virtual void Virtual0D(); virtual void Virtual0E(); virtual void Virtual0F();
    virtual void Virtual10(); virtual void Virtual11();
};

// Calls virtual slot 0x11 (+0x88): a compiler ??_9 vcall thunk, see NOTES.md.
// 0x0000000140F9D2A0
void sub_0000000140F9D2A0(D2Object140F9D2A0Strc* pObject)
{
    pObject->Virtual11();
}

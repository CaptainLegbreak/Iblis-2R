// Microsoft's std::_Tree_unchecked_const_iterator<...>::operator--, from the library's own header (<xtree>).
struct Node_1415378A0
{
    Node_1415378A0* _Left;      // 0x00
    Node_1415378A0* _Parent;    // 0x08
    Node_1415378A0* _Right;     // 0x10
    char _Color;                // 0x18
    char _Isnil;                // 0x19
};

struct TreeIterator_1415378A0
{
    Node_1415378A0* _Ptr;

    static Node_1415378A0* _Max(Node_1415378A0* _Pnode)
    {
        while (!_Pnode->_Right->_Isnil)
            _Pnode = _Pnode->_Right;
        return _Pnode;
    }
    TreeIterator_1415378A0& operator--();
};

// 0x00000001415378A0
TreeIterator_1415378A0& TreeIterator_1415378A0::operator--()
{
    if (_Ptr->_Isnil)
        _Ptr = _Ptr->_Right;
    else if (_Ptr->_Left->_Isnil)
    {
        Node_1415378A0* _Pnode;
        while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Left)
            _Ptr = _Pnode;
        if (!_Ptr->_Isnil)
            _Ptr = _Pnode;
    }
    else
        _Ptr = _Max(_Ptr->_Left);
    return *this;
}

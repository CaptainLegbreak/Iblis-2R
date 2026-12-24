struct Node_1405EC450 { char pad[0x30]; Node_1405EC450* pParent; char pad38[0x19]; bool bVisible; };

// 0x00000001405EC450
bool sub_00000001405EC450(Node_1405EC450* pNode)
{
    if (!pNode->bVisible)
        return false;
    if (pNode->pParent && !sub_00000001405EC450(pNode->pParent))
        return false;
    return true;
}

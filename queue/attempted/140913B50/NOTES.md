
## 2r-m2zg (claude), 2026-12-22 12:25:52Z

# 0x140913B50

EnTT 3.6 `basic_view<entity, exclude_t<>, Component>::each(visitor)`, instantiated from the published header. The visitor sets a camera's exposure
and copies the place of the one that has a certain component. All code is right but two choices of the frame (27 bytes): the image keeps the
component iterator's temporary in the higher slot and the entity iterator's in the lower one, and doesn't use rdx's home slot (0xF8) for a saved
register, as if a local lived there. The entity goes to the visitor by const reference: that settled the order of the two loads.
Tried: a local view object, a handle, the optional copied, taken by reference, by value(), a const and a non-const visitor.

# JsonCpp 0.5.0 in the game (0x1414A4820 to 0x1414A9B30)

Version settled by the messages: "integer out of signed integer range" is 0.5.0's; 0.6.0 says "LargestInt out of Int range". Public domain. Source: SourceForge, jsoncpp-src-0.5.0.tar.gz.
Built with /EHsc (`// iblis: eh:sc`), NDEBUG, and the game's inline operator new and delete.

Equal: 1414A4820 codePointToUTF8, 1414A51F0 readToken, 1414A7FC0 Value(ValueType), 1414A84A0 operator=, 1414A8B80 and 1414A8EB0 the const lookups.
Equal but blocked:
- 1414A9190 setComment: its unwind code calls operator delete[], which the linker folded into 0x1405462D0; the name check only knows that as operator delete. File: wip/1414A9190.waits.cpp.
- 1414A80F0 Value(const Value&): needs 1414A9570 (_Copy_nodes), where only the order of two argument loads differs (rcx first for the Value copy). 1414A9360 has the same difference.
- 1414A83A0 ~Value: bytes equal, the unwind table has one more state.
Near: 1414A88D0 operator[](UInt), 1414A8C30 resolveReference: call 1414A9360 out of line instead of inlining the insert.
Not tried: the rest of the reader (1414A5580 readComment, 1414A57D0, 1414A5CB0, 1414A5FC0, 1414A6410 decodeDouble, 1414A6B10 decodeUnicodeEscapeSequence, 1414A6E70 getFormatedErrorMessages).

How: mkjson.py makes the whole module, idt.py (../freetype) finds which compiled function is which, jgen.py and al.py write the self-contained files.

# JsonCpp 0.5.0 in the game (0x141532E60 to 0x141538170)

Version settled by the messages: "integer out of signed integer range" is 0.5.0's; 0.6.0 says "LargestInt out of Int range". Public domain. Source: SourceForge, jsoncpp-src-0.5.0.tar.gz.
Built with /EHsc (`// iblis: eh:sc`), NDEBUG, and the game's inline operator new and delete.

Equal: 141532E60 codePointToUTF8, 141533830 readToken, 141536600 Value(ValueType), 141536AE0 operator=, 1415371C0 and 1415374F0 the const lookups.
Equal but blocked:
- 1415377D0 setComment: its unwind code calls operator delete[], which the linker folded into 0x1405B4DA0; the name check only knows that as operator delete. File: wip/1415377D0.waits.cpp.
- 141536730 Value(const Value&): needs 141537BB0 (_Copy_nodes), where only the order of two argument loads differs (rcx first for the Value copy). 1415379A0 has the same difference.
- 1415369E0 ~Value: bytes equal, the unwind table has one more state.
Near: 141536F10 operator[](UInt), 141537270 resolveReference: call 1415379A0 out of line instead of inlining the insert.
Not tried: the rest of the reader (141533BC0 readComment, 141533E10, 1415342F0, 141534600, 141534A50 decodeDouble, 141535150 decodeUnicodeEscapeSequence, 1415354B0 getFormatedErrorMessages).

How: mkjson.py makes the whole module, idt.py (../freetype) finds which compiled function is which, jgen.py and al.py write the self-contained files.

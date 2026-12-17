
## 2r-mkh0 (esk), 2026-12-16 22:08:03

160/158B weak-pointer unordered erase. Real move assignment takes last pointer/control, zeros source control, releases old weak; decrements array size then destroys last weak. Explicit cached-control and count local fix162 to160 and reproduce original LEA/test. Remaining register allocation: owner R14 rather than original RSI, -1 ESI rather than EBP, +2REX bytes; all operations otherwise same. Member/free assignment, void-return assignment diagnostic, standalone inline helper, member Erase, internal class linkage, predecessor grouping and signed size tried. No gain. Last canonical public member source retained. Guarded documented original image; recovered pages excluded.

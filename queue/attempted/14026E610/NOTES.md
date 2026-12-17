
## 2r-lanes0709-esk (esk), 2026-12-16 22:29:51

Observed item color at1BC, fallback item-type12E to verified26DAD0 recordE3; count1328. Plain earlyreturn gives raw177/norm170 vs183, shared epilogue. Assignment/else gives raw194/norm187: matches duplicated epilogues but copies item intoR9 and uses EDX color vs native originalRDX and ECX color, causing extra3B plus register encodings. Inline validated table-slot helper inert. Calling validated table accessor twice increases213 normalized and adds redundant validation; rejected. Five bounded probes, no ABI/flags changes.


## 2r-mkh0 (esk), 2026-12-19 06:21:28

Fresh first source-led attempt, ordinary Items448 row-vector move constructor. Exact parent268150 independently proves its role; full supported93847 LoadCodeTxt/LoadShortTxt shows scalar-zero initialization followed by MoveFrom. Current Items parent proves448B all-trivial row extent. Only direct ordinary allocator dependency. No unknown function role inferred.

Two valid scratch bodies: direct actual move constructor and actual supported constructor-to-inline-MoveFrom boundary. Both404/native404,20 differing operand bytes: native selfRSI/endRDI versus ours selfRDI/endRSI. Count/allocate/ownership operations and full448-byte POD copy are otherwise exact. The copy first begins the trivial destination lifetime with default placement construction, then assigns the whole row; standard header-light placement new avoids the current missing crtdbg.h without flags or setup changes. No invented padding, qualifiers, barriers, fake uses, or arithmetic probes. No EQUAL claim. Preserve source for a fresh owner with a genuinely new source mechanism.

Stock tools and exact official pinned image only; no legacy compatibility runner.

## 2r-lanes0406-esk (esk), 2026-12-19 14:19:57

Fresh first source-led attempt, ordinary Items448 row-vector move constructor. Exact parent268150 independently proves its role; full supported93847 LoadCodeTxt/LoadShortTxt shows scalar-zero initialization followed by MoveFrom. Current Items parent proves448B all-trivial row extent. Only direct ordinary allocator dependency. No unknown function role inferred.

Two valid scratch bodies: direct actual move constructor and actual supported constructor-to-inline-MoveFrom boundary. Both404/native404,20 differing operand bytes: native selfRSI/endRDI versus ours selfRDI/endRSI. Count/allocate/ownership operations and full448-byte POD copy are otherwise exact. The copy first begins the trivial destination lifetime with default placement construction, then assigns the whole row; standard header-light placement new avoids the current missing crtdbg.h without flags or setup changes. No invented padding, qualifiers, barriers, fake uses, or arithmetic probes. No EQUAL claim. Preserve source for a fresh owner with a genuinely new source mechanism.

Stock tools and exact official pinned image only; no legacy compatibility runner.

## 2r-lanes0406-esk fresh real-placement/copy-construction probe
Original owner independently confirmed never tested actual <vcruntime_new.h> nor copy construction (only custom globalplacement/default+assignment). Fresh stock grant/ownership separately inspected. ONE meaningful source probe: real standard placement operator plus `new(out)ItemRow(*first)` to start trivial row lifetime by actual copying on fresh owned destination. Reproduces EXACT same404/native404 and20 selfRSI/endRDI operand differences as old source; no benefit. Actual supported header compiles without missingSDK crtdbg; no settings/checker/flags changes. All source APIs, rowextent448, allocation and ownership retained. No alias lies/fakeclobbers/qualifiers/padding. No more RA grammar justified; portable current source keeps real header/copy lifetime.

# Blizzard's generated protobuf sources

The game's network and telemetry messages are protobuf messages. Their source is a `.proto` file each; protobuf's
compiler, protoc, writes the C++ (`x.pb.h`, `x.pb.cc`) that Blizzard compiled. All of it is here, under Blizzard's names.

| file | what it is |
|---|---|
| `x.proto` | the source file, written back out of the descriptor the image carries (`tools/proto_sources.py`) |
| `x.pb.h`, `x.pb.cc` | what Blizzard's protoc writes for it. The only additions: the address of each member and default instance the image shows, an `#ifdef` around accessors retail keeps out of line, and `generated_ltcg.h` |
| `x.ltcg.h` | declarations of the message helpers (`MessageSizeNoVirtual` and the like) retail keeps out of line for this file's messages, with their addresses |

## How we know it is the original

- **Line numbers.** Every generated `MergeFrom` holds the line it is on in its `.pb.cc` (`GOOGLE_CHECK`). All 513 that
  can be compared agree, once each file's header is given one constant number of extra lines (11 in 118 of 126 files).
- **Bytes.** Compiled whole, with no changes per function, thousands of functions come out equal to the image's.
- **Addresses.** 5,746 symbols read from the relocations of those functions: no name has two addresses. Each message's
  vtable gives the same functions the relocations do.

## Blizzard's protoc

protobuf 2.6.0 (`package_cache\protobuf_blz\2.6.0.31`, says the image) with one change that shows: a string field is
checked for UTF-8 once, when it is parsed, and a bad one fails the parse (Google's only logs, and checks again when
writing). `contrib/protobuf/protobuf_blz.patch` makes that change; the line numbers above fix its shape. What the extra
lines at the top of each file are is not known: `generated_ltcg.h` and blank lines stand there.

`string` is Blizzard's own class (`D2R/BlzString.h`), and memory comes from the game's allocator.

## Using it

`python tools/protogen.py <VA>` cuts a function out of its file as a candidate and finds the variant that matches:
link-time code generation inlined different helpers in different functions, and only the switches at the top of a
candidate (`#define IBLIS_...`) say which. They describe the retail build, not the source.

The files are generated: change the scripts in `contrib/protobuf/`, not these.

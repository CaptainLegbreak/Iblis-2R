// bgs::protocol::BGSFieldOptions::~BGSFieldOptions, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BGSFieldOptions* BGSFieldOptions_default_instance_;   // 0x0000000141E103D8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::BGSFieldOptions::SharedDtor() {
  if (realized_enum_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete realized_enum_;
  }
  if (this != BGSFieldOptions_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::BGSFieldOptions::~BGSFieldOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.BGSFieldOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::BGSFieldOptions::BGSFieldOptions() {}

// 0x000000014128F980 thunk vdtor:bgs::protocol::BGSFieldOptions

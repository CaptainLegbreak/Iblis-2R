// bgs::protocol::EmbedHTML::~EmbedHTML, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static EmbedHTML* EmbedHTML_default_instance_;   // 0x0000000141E104B8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::EmbedHTML::SharedDtor() {
  if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete content_;
  }
  if (this != EmbedHTML_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EmbedHTML::~EmbedHTML() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EmbedHTML)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::EmbedHTML::EmbedHTML() {}

// 0x00000001412A99F0 thunk vdtor:bgs::protocol::EmbedHTML

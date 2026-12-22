// bgs::protocol::EmbedImage::~EmbedImage, as protoc wrote it in embed_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static EmbedImage* EmbedImage_default_instance_;   // 0x0000000141E104B0
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::EmbedImage::SharedDtor() {
  if (url_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete url_;
  }
  if (this != EmbedImage_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EmbedImage::~EmbedImage() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EmbedImage)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::EmbedImage::EmbedImage() {}

// 0x00000001412A8B30 thunk vdtor:bgs::protocol::EmbedImage

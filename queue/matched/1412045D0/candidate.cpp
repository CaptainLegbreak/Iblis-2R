// bgs::protocol::whisper::v1::WhisperView::~WhisperView, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static WhisperView* WhisperView_default_instance_;   // 0x0000000141E0FE38
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::whisper::v1::WhisperView::SharedDtor() {
  if (sender_battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete sender_battle_tag_;
  }
  if (this != WhisperView_default_instance_) {
    delete sender_id_;
    delete view_marker_;
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::WhisperView::~WhisperView() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.WhisperView)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::whisper::v1::WhisperView::WhisperView() {}

// 0x00000001412045D0 thunk vdtor:bgs::protocol::whisper::v1::WhisperView

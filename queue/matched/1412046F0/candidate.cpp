// bgs::protocol::whisper::v1::WhisperView::New, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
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

IBLIS_SHCTOR void bgs::protocol::whisper::v1::WhisperView::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  sender_id_ = NULL;
  view_marker_ = NULL;
  sender_battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::WhisperView::WhisperView()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.WhisperView)
}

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

// 0x00000001412046F0
bgs::protocol::whisper::v1::WhisperView* bgs::protocol::whisper::v1::WhisperView::New() const {
  return new WhisperView;
}

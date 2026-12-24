// RepeatedPtrField<bgs::protocol::whisper::v1::WhisperView>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace whisper { namespace v1 { class WhisperView; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::whisper::v1::WhisperView* RepeatedPtrField< ::bgs::protocol::whisper::v1::WhisperView>::Add();   // 0x00000001411D88D0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static WhisperView* WhisperView_default_instance_;   // 0x0000000141D20C10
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

namespace google {
namespace protobuf {

// 0x00000001411D88D0
template <> ::bgs::protocol::whisper::v1::WhisperView* RepeatedPtrField< ::bgs::protocol::whisper::v1::WhisperView>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google

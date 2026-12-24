// bgs::protocol::channel::v2::SuggestionAddedNotification::mutable_suggestion, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_SuggestionAddedNotification_suggestion
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Suggestion* Suggestion_default_instance_;   // 0x0000000141E0F9E8
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::Suggestion::SharedCtor() {
  _cached_size_ = 0;
  channel_id_ = NULL;
  suggester_ = NULL;
  suggestee_ = NULL;
  creation_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::Suggestion::Suggestion()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.Suggestion)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::Suggestion::SharedDtor() {
  if (this != Suggestion_default_instance_) {
    delete channel_id_;
    delete suggester_;
    delete suggestee_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::Suggestion::~Suggestion() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.Suggestion)
  SharedDtor();
}

// 0x00000001411DC920
::bgs::protocol::channel::v2::Suggestion* bgs::protocol::channel::v2::SuggestionAddedNotification::mutable_suggestion() {
  set_has_suggestion();
  if (suggestion_ == NULL) suggestion_ = new ::bgs::protocol::channel::v2::Suggestion;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.SuggestionAddedNotification.suggestion)
  return suggestion_;
}

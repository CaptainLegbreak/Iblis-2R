// bgs::protocol::channel::v2::SendMessageNotification::mutable_message, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_SendMessageNotification_message
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelMessage* ChannelMessage_default_instance_;   // 0x0000000141D20810
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelMessage::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  author_id_ = NULL;
  content_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  creation_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelMessage::ChannelMessage()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelMessage)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelMessage::SharedDtor() {
  if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete content_;
  }
  if (this != ChannelMessage_default_instance_) {
    delete author_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelMessage::~ChannelMessage() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelMessage)
  SharedDtor();
}

// 0x0000000141157F80
::bgs::protocol::channel::v2::ChannelMessage* bgs::protocol::channel::v2::SendMessageNotification::mutable_message() {
  set_has_message();
  if (message_ == NULL) message_ = new ::bgs::protocol::channel::v2::ChannelMessage;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.SendMessageNotification.message)
  return message_;
}

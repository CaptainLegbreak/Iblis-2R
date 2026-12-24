// bgs::protocol::friends::v2::client::UpdateFriendStateRequest::mutable_options, as protoc wrote it in friends_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_UpdateFriendStateRequest_options
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::UpdateFriendStateOptions::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::UpdateFriendStateOptions::UpdateFriendStateOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.UpdateFriendStateOptions)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::UpdateFriendStateOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::UpdateFriendStateOptions::~UpdateFriendStateOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.UpdateFriendStateOptions)
  SharedDtor();
}

// 0x000000014108CE50
::bgs::protocol::friends::v2::client::UpdateFriendStateOptions* bgs::protocol::friends::v2::client::UpdateFriendStateRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::friends::v2::client::UpdateFriendStateOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.friends.v2.client.UpdateFriendStateRequest.options)
  return options_;
}
